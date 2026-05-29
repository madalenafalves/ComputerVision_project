#include "GalleryImage.h"
#include "ofxOpenCv.h"

void GalleryImage::load(string path, float posX, float posY) {

    filePath = path;

    image.load(path);

    x = posX;
    y = posY;
    targetX = posX;
    targetY = posY;

    width = 200;
    height = 150;
    brightness = 255;
    alpha = 255;

    isDragging = false;

    analyzeImage();
}

//--------------------------------------------------------------
void GalleryImage::draw() {

    image.draw(x, y, width, height);

    ofNoFill();
    ofSetColor(255);
    ofDrawRectangle(x, y, width, height);
    ofFill();
}

//--------------------------------------------------------------
bool GalleryImage::inside(int mx, int my) {

    return (mx > x &&
            mx < x + width &&
            my > y &&
            my < y + height);
}

//--------------------------------------------------------------
bool GalleryImage::mousePressed(int mouseX, int mouseY) {

    if (inside(mouseX, mouseY)) {

        isDragging = true;

        offsetX = mouseX - x;
        offsetY = mouseY - y;

        return true;
    }

    return false;
}

//--------------------------------------------------------------
void GalleryImage::mouseDragged(int mouseX, int mouseY) {

    if (isDragging) {
        x = mouseX - offsetX;
        y = mouseY - offsetY;
    }
}

//--------------------------------------------------------------
void GalleryImage::mouseReleased() {
    isDragging = false;
}

//--------------------------------------------------------------
void GalleryImage::analyzeImage() {

    int w = image.getWidth();
    int h = image.getHeight();

    if (w <= 0 || h <= 0) {
        luminance = 0;
        variance = 0;
        edgeDensity = 0;
        return;
    }

    // -------------------------
    // LUMINANCE
    // -------------------------
    float sum = 0;
    float sumSq = 0;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {

            ofColor c = image.getColor(x, y);
            float value = (c.r + c.g + c.b) / 3.0f;
            sum += value;
            sumSq += value * value;
        }
    }

    luminance = sum / (w * h);
    variance = (sumSq / (w * h)) - (luminance * luminance);

    // -------------------------
    // EDGE DETECTION (OpenCV)
    // -------------------------

    cvImage.allocate(w, h);
    grayImage.allocate(w, h);
    edgeImage.allocate(w, h);

    cvImage.setFromPixels(image.getPixels());

    grayImage = cvImage;
    edgeImage = grayImage;

    // Use OpenCV's Canny function on the underlying images
    cvCanny(grayImage.getCvImage(), edgeImage.getCvImage(), 50, 150);

    edgeDensity = edgeImage.countNonZeroInRegion(0, 0, w, h);
}
