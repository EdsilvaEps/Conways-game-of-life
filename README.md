# Conway's Game of Life in Qt
## Programming Test Assignment Done for Neagen Oy

Description: Edit ImageViewer application example of Qt5 so that it calculates a game-of-life animation for source image

### Theory: https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life

### Prerequisites: Qt5 installation + compiler, Linux or Windows OS
- Qt5 open source can be downloaded from: https://www.qt.io/download-qt-installer-oss
- Microsoft Visual Studio 2022 community edition or GNU build system in Linux

### Example skeleton found from .zip file
- Originally in .\Qt5.6.0\Examples\Qt-5.6\qtbase\widgets\widgets\imageviewer
- In windows you can use Qt Creator to configure/compile/run project
- If using just command prompt or Linux, run 'qmake imageviewer.pro' to create Makefiles

### Details:
- Add processor.h and processor.cpp files that define Processor class implemented in C++
- Add new source files to imageviewer project (in Qt Creator or manually to imageviewer.pro)
- Add Processor member variable to ImageViewer.class
- Implement image processing methods in Processor class
- When the user loads an image, forward it to Processor class for futher processing
- Make a grayscale version of the image and use thresholding to create a black and white only image
- Use Qt's timer (QTimer or QObject::startTimer) in a multishot mode
- Implement game-of-life processing to image's white and black pixels in timer's timeout method
- Forward the animated image to ImageViewer class for displaying it to user (ImageViewer::setImage())
- Repeat the animation

![screenshot](imageviewer_demo.gif)