#pragma once

#include "ofMain.h"
#include "GalleryImage.h"
#include "ofxXmlSettings.h"
#include "ofxOpenCv.h"
#include "opencv2/opencv.hpp"

class ofApp : public ofBaseApp {

public:

    //--------------------------------------------------
    // GALLERY

    vector<GalleryImage> gallery;

    float zoom = 1.0f;

    int selectedImage = -1;

    bool fullscreenMode = false;

    int activeIndex = -1;

    //--------------------------------------------------
    // XML

    ofxXmlSettings xml;

    //--------------------------------------------------
    // WEBCAM

    ofVideoGrabber webcam;

    //--------------------------------------------------
    // OPENCV

    ofxCvColorImage colorImg;

    ofxCvGrayscaleImage grayImage;
    ofxCvGrayscaleImage prevGrayImage;
    ofxCvGrayscaleImage diffImage;

    //--------------------------------------------------
    // MOTION

    float motionAmount = 0;

    //--------------------------------------------------
    // GESTURES

    float motionX = 0;
    float previousMotionX = 0;

    //--------------------------------------------------
    // FACE DETECTION

    ofxCvHaarFinder faceFinder;

    //--------------------------------------------------
    // IMERSÃO

    ofSoundPlayer ambientSound;

    float mouseInfluence = 0;

    //--------------------------------------------------
    // NAVIGATION STATE
    int currentIndex = 0;

    //--------------------------------------------------
    // PLAY / PAUSE
    bool isPlaying = true;

    //--------------------------------------------------

    void setup();

    void update();

    void draw();

    //--------------------------------------------------

    void mousePressed(int x, int y, int button);

    void mouseDragged(int x, int y, int button);

    void mouseReleased(int x, int y, int button);

    void mouseScrolled(int x, int y, float scrollX, float scrollY);

    void mouseMoved(int x, int y);

    void keyPressed(int key);

    //--------------------------------------------------

    void saveXML();

    void loadXML();

    //--------------------------------------------------

    float getDistance(GalleryImage a, GalleryImage b);

    //--------------------------------------------------
    void nextImage();
    void prevImage();
    void togglePlayPause();
    void goToSimilar();
};