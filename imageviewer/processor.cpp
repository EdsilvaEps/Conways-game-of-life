#include "processor.h"

Processor::Processor(QObject *parent): QObject(parent)
{
    timer = new QTimer(this);
    timer->setSingleShot(false); // setup timer for continuous usage

    connect(timer, &QTimer::timeout, this, &Processor::processFrame);

}

void Processor::makeBinaryImage(QImage *img)
{
    //qDebug() << Q_FUNC_INFO;
    QImage processedImg = img->convertToFormat(QImage::Format_Grayscale8);
    if(!processedImg.isNull()){

        // apply threshold on every pixel to transform grayscale image into binary black and white
        int threshold = 128;
        for(int i = 0; i < processedImg.width(); i++){
            for(int j = 0; j < processedImg.height(); j++){
                int grayValue = qGray(processedImg.pixel(i,j)); // extract grayscale value from this specific pixel
                int bwValue = grayValue < threshold ? 0 : 255;
                processedImg.setPixel(i,j, qRgb(bwValue, bwValue, bwValue)); // write the new black or white pixel
            }
        }

        *img = processedImg;
    }
    else {
        qDebug() << "Failed to convert to grayscale";
    }
}

void Processor::startGame(const QImage &img, long timeout)
{
    displayImg = img;
    makeBinaryImage(&displayImg);

    if(timeout < 100) timeout = 100; // avoid too short timeouts
    timer->stop(); // cleanup previous timer
    timer->setInterval(timeout);
    timer->start();

}

void Processor::processFrame()
{
    //qDebug() << Q_FUNC_INFO;
    swapImg = displayImg; // create a copy of the last frame for modification
    for(int x = 0; x < displayImg.width(); x++){
        for(int y = 0; y < displayImg.height(); y++){
            int cellValue = isAlive(x,y, displayImg) ? ALIVE : DEAD;
            swapImg.setPixel(x,y, qRgb(cellValue, cellValue, cellValue));
        }
    }
    displayImg = swapImg;

    emit frameUpdated(displayImg);

}

bool Processor::isAlive(const int x, const int y, const QImage &frame)
{
    int aliveNeighbors = 0;
    //qDebug() << "isAlive: coordinates: x: " << x << " y: " << y;

    // testing left adjancent cell/pixel
    if(x > 0 && qGray(frame.pixel(x-1,y)) == ALIVE) aliveNeighbors++;
    // testing right adjacent cell
    if(x < frame.width()-1 && qGray(frame.pixel(x+1,y)) == ALIVE) aliveNeighbors++;
    // testing upper cell
    if(y > 0 && qGray(frame.pixel(x,y-1)) == ALIVE) aliveNeighbors++;
    // testing lower cell
    if(y < frame.height()-1 && qGray(frame.pixel(x,y+1)) == ALIVE) aliveNeighbors++;

    // testing upper left cell
    if(y > 0 && x > 0 && qGray(frame.pixel(x-1,y-1)) == ALIVE) aliveNeighbors++;
    // testing upper right cell
    if(y > 0 && x < frame.width()-1 && qGray(frame.pixel(x+1,y-1)) == ALIVE) aliveNeighbors++;
    // testing lower left cell
    if(y < frame.height()-1 && x > 0 && qGray(frame.pixel(x-1,y+1)) == ALIVE) aliveNeighbors++;
    // testing lower right cell
    if(y < frame.height()-1 && x < frame.width()-1 && qGray(frame.pixel(x+1,y+1)) == ALIVE) aliveNeighbors++;

    // any live cell with fewer than two neighbours dies, as if by underpopulation
    if(qGray(frame.pixel(x,y)) == ALIVE && aliveNeighbors < 2) return false;
    // any live cell with two or three live neighbors lives on the next generation
    if(qGray(frame.pixel(x,y)) == ALIVE && (aliveNeighbors == 2 || aliveNeighbors == 3)) return true;
    // any live cell with more than three live neighbours dies, as if by overpopulation
    if(qGray(frame.pixel(x,y)) == ALIVE && aliveNeighbors > 3) return false;
    // any dead cell with exactly three neighbours becomes a live cell, as if by reproduction
    if(qGray(frame.pixel(x,y)) == DEAD && aliveNeighbors == 3) return true;

    return false;

}
