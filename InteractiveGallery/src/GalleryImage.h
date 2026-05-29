#pragma once
#include "ofMain.h"
#include "ofxOpenCv.h"

class GalleryImage {
public:

    ofImage image;
    string filePath;

    float x;
    float y;

    float width;
    float height;

    bool isDragging;
    float offsetX;
    float offsetY;

    float luminance = 0;
    float edgeDensity = 0;

    float targetX;   
    float targetY;

    float variance = 0;
    float scale = 1.0f;

    float brightness;
    float alpha;

    // OpenCV
    ofxCvColorImage cvImage;
    ofxCvGrayscaleImage grayImage;
    ofxCvGrayscaleImage edgeImage;

    void load(string path, float posX, float posY);

    void draw();

    bool mousePressed(int mouseX, int mouseY);

    void mouseDragged(int mouseX, int mouseY);

    void mouseReleased();

    void analyzeImage();

    bool inside(int mx, int my);
};
