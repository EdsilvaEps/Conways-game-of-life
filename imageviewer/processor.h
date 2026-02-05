#ifndef PROCESSOR_H
#define PROCESSOR_H

#include <QObject>
#include <QImage>
#include <QDebug>
#include <QColor>
#include <QTimer>

class Processor : public QObject
{
    Q_OBJECT
public:
    explicit Processor(QObject *parent = nullptr);
    // kicks-off the game, takes an initial image and timeout
    void startGame(const QImage &img, long int timeout=500);

private slots:
    // this listener is called at the end of the timeout, to generate a new frame
    void processFrame();

private:

    // check if the cell with provided coordinates will live according to the rules of the game
    bool isAlive(const int x, const int y, const QImage &frame);
    // use grayscale transform and thresholding to covert color image into black and white
    void makeBinaryImage(QImage *img);

    QImage swapImg, displayImg;
    QTimer *timer;
    const int ALIVE = 255;
    const int DEAD = 0;

signals:
    // signal generated when a new frame of the game is created
    void frameUpdated(QImage newFrame);

};

#endif // PROCESSOR_H
