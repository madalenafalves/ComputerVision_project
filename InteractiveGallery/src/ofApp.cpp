#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {

    ofBackground(20);

    //--------------------------------------------------
    // IMAGES

    GalleryImage img1;
    img1.load("360_F_10299968_1z4xdoUIBgeQ4GVKqsf1sg9sot3Qe6RV.jpg", 100, 100);

    GalleryImage img2;
    img2.load("360_F_485540961_amLaOGOx8vdPhaI1LL1GtViA3wSw3PvL.jpg", 400, 200);

    GalleryImage img3;
    img3.load("canva-beautiful-hillscape-with-vibrant-rainbow-and-colorful-wildflower-MAG01EQs38o.jpg", 700, 150);

    gallery.push_back(img1);
    gallery.push_back(img2);
    gallery.push_back(img3);

    //--------------------------------------------------
    // XML

    loadXML();

    //--------------------------------------------------
    // WEBCAM

    webcam.setup(640, 480);

    //--------------------------------------------------
    // OPENCV

    colorImg.allocate(640, 480);
    grayImage.allocate(640, 480);
    prevGrayImage.allocate(640, 480);
    diffImage.allocate(640, 480);

    //--------------------------------------------------
    // FACE DETECTION

    faceFinder.setup("haarcascade_frontalface_default.xml");

    //--------------------------------------------------
    // SOM 

    ambientSound.load("ambient.mp3");
    ambientSound.setLoop(true);
    ambientSound.play();

    isPlaying = true;

    //--------------------------------------------------
    // STATE INIT
    activeIndex = 0;
    zoom = 1.0f;
}

//--------------------------------------------------------------
void ofApp::update() {

    webcam.update();

    if (webcam.isFrameNew()) {

        colorImg.setFromPixels(webcam.getPixels());
        grayImage = colorImg;

        //--------------------------------------------------
        // MOTION DETECTION

        if (prevGrayImage.bAllocated) {

            diffImage.absDiff(prevGrayImage, grayImage);
            diffImage.threshold(30);

            motionAmount =
                diffImage.countNonZeroInRegion(0, 0, 640, 480);

            //--------------------------------------------------
            // STRONG MOTION → REORGANIZE

            if (motionAmount > 50000) {

                for (auto& img : gallery) {
                    img.targetX = ofRandom(100, 1200);
                    img.targetY = ofRandom(100, 700);
                }
            }

            //--------------------------------------------------
            // ZOOM

            if (motionAmount > 80000) {
                zoom += 0.01;
            }

            zoom = ofClamp(zoom, 0.5, 3.0);

            //--------------------------------------------------
            // SWIPE

            int totalX = 0;
            int totalPixels = 0;

            unsigned char* pixels = diffImage.getPixels().getData();

            for (int y = 0; y < 480; y += 10) {
                for (int x = 0; x < 640; x += 10) {

                    int index = y * 640 + x;

                    if (pixels[index] > 0) {
                        totalX += x;
                        totalPixels++;
                    }
                }
            }

            if (totalPixels > 0) {

                motionX = totalX / totalPixels;
                float dx = motionX - previousMotionX;

                if (dx > 30) {
                    activeIndex++;
                    if (activeIndex >= gallery.size())
                        activeIndex = 0;
                }

                if (dx < -30) {
                    activeIndex--;
                    if (activeIndex < 0)
                        activeIndex = gallery.size() - 1;
                }

                previousMotionX = motionX;
            }
        }

        prevGrayImage = grayImage;

        //--------------------------------------------------
        // FACE DETECTION

        faceFinder.findHaarObjects(grayImage);
    }

    //--------------------------------------------------
    // IMERSÃO + LÓGICA

    for (int i = 0; i < gallery.size(); i++) {

        //--------------------------------------------------
        // SMOOTH MOVEMENT
        gallery[i].x = ofLerp(gallery[i].x, gallery[i].targetX, 0.05);
        gallery[i].y = ofLerp(gallery[i].y, gallery[i].targetY, 0.05);

        //--------------------------------------------------
        // SPOTLIGHT
        float dMouse = ofDist(mouseX, mouseY, gallery[i].x, gallery[i].y);
        gallery[i].brightness = ofClamp(ofMap(dMouse, 0, 300, 255, 80), 80, 255);

        //--------------------------------------------------
        // FOG / DEPTH
        gallery[i].alpha = ofClamp(ofMap(dMouse, 0, 800, 255, 40), 40, 255);

        //--------------------------------------------------
        // SOUND
        float volume = ofMap(dMouse, 0, 600, 1.0, 0.0, true);
        ambientSound.setVolume(volume);
    }

    //--------------------------------------------------
    // FEATURE BEHAVIOR

    for (int i = 0; i < gallery.size(); i++) {

        float depth =
            ofMap(gallery[i].luminance, 0, 255, 0.5, 1.5);

        gallery[i].scale = depth;

        if (gallery[i].edgeDensity > 10000) {
            gallery[i].width = 220;
            gallery[i].height = 220;
        } else {
            gallery[i].width = 150;
            gallery[i].height = 150;
        }

        float noise =
            ofNoise(ofGetElapsedTimef() + i * 10);

        gallery[i].y +=
            (noise - 0.5) * gallery[i].variance * 0.05;
    }

    //--------------------------------------------------
    // GROUPING

    for (int i = 0; i < gallery.size(); i++) {

        for (int j = i + 1; j < gallery.size(); j++) {

            float d = getDistance(gallery[i], gallery[j]);

            if (d < 40) {
                gallery[i].targetX = gallery[j].x;
                gallery[i].targetY = gallery[j].y;
            }
        }

        gallery[i].x += (gallery[i].targetX - gallery[i].x) * 0.05;
        gallery[i].y += (gallery[i].targetY - gallery[i].y) * 0.05;
    }

    //--------------------------------------------------------------
    // PLAY STATE CONTROL SOUND
    if (!isPlaying) {
    ambientSound.setVolume(0);
    }
}

//--------------------------------------------------------------
void ofApp::draw() {

    if (fullscreenMode && activeIndex >= 0 && activeIndex < gallery.size()) {

    ofSetColor(255);

    gallery[activeIndex].image.draw(
        0, 0,
        ofGetWidth(),
        ofGetHeight()
    );

    return;
    }

    //--------------------------------------------------
    // GALLERY

    ofPushMatrix();
    ofScale(zoom, zoom);

    for (int i = 0; i < gallery.size(); i++) {

        ofPushStyle();

        //--------------------------------------------------
        // IMAGE (FOG + LIGHT)
        ofSetColor(255, gallery[i].alpha);

        gallery[i].image.draw(
            gallery[i].x,
            gallery[i].y,
            gallery[i].width,
            gallery[i].height
        );

        //--------------------------------------------------
        // BRIGHTNESS OVERLAY
        ofSetColor(255, gallery[i].brightness * 0.3);

        ofDrawRectangle(
            gallery[i].x,
            gallery[i].y,
            gallery[i].width,
            gallery[i].height
        );

        ofPopStyle();

        //--------------------------------------------------
        // METADATA
        float dMouse =
            ofDist(mouseX, mouseY, gallery[i].x, gallery[i].y);

        if (dMouse < 250) {

            float a = ofMap(dMouse, 0, 250, 255, 0);
            ofSetColor(255, a);

            ofDrawBitmapStringHighlight(
                "L: " + ofToString(gallery[i].luminance) +
                "\nE: " + ofToString(gallery[i].edgeDensity) +
                "\nV: " + ofToString(gallery[i].variance),
                gallery[i].x + 10,
                gallery[i].y - 10
            );
        }

        //--------------------------------------------------
        // ACTIVE
        if (i == activeIndex) {

            ofNoFill();
            ofSetColor(255, 0, 150);

            ofDrawRectangle(
                gallery[i].x - 5,
                gallery[i].y - 5,
                gallery[i].width + 10,
                gallery[i].height + 10
            );

            ofFill();
        }
    }

    ofPopMatrix();

    //--------------------------------------------------
    // DEBUG

    webcam.draw(20, 20, 160, 120);
    diffImage.draw(200, 20, 160, 120);

    //--------------------------------------------------
    // FACE DETECTION VISUAL
    ofNoFill();
    ofSetColor(0, 255, 0);

    for (auto& b : faceFinder.blobs) {

        ofRectangle r = b.boundingRect;

        ofDrawRectangle(
            20 + r.x * 0.25,
            20 + r.y * 0.25,
            r.width * 0.25,
            r.height * 0.25
        );
    }

    ofFill();
}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button) {

    for (int i = gallery.size() - 1; i >= 0; i--) {

        if (gallery[i].mousePressed(x, y)) {

            selectedImage = i;
            activeIndex = i;

            fullscreenMode = true;

            break;
        }
    }
}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button) {

    for (auto& img : gallery) {

        img.mouseDragged(x, y);
    }
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button) {

    for (auto& img : gallery) {

        img.mouseReleased();
    }
}

//--------------------------------------------------------------
void ofApp::mouseScrolled(
    int x,
    int y,
    float scrollX,
    float scrollY
) {

    zoom += scrollY * 0.05f;

    zoom = ofClamp(zoom, 0.5f, 3.0f);
}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y) {

    activeIndex = -1;

    for (int i = 0; i < gallery.size(); i++) {

        if (gallery[i].inside(x, y)) {

            activeIndex = i;
        }
    }
}

//--------------------------------------------------------------
void ofApp::saveXML() {

    xml.clear();

    xml.addTag("gallery");

    xml.pushTag("gallery");

    for (int i = 0; i < gallery.size(); i++) {

        xml.addTag("media");

        xml.pushTag("media", i);

        xml.addValue(
            "file",
            gallery[i].filePath
        );

        xml.addValue("x", gallery[i].x);

        xml.addValue("y", gallery[i].y);

        xml.addValue(
            "meanLuminance",
            gallery[i].luminance
        );

        xml.addValue(
            "edgeDensity",
            gallery[i].edgeDensity
        );

        xml.addValue(
            "variance",
            gallery[i].variance
        );

        xml.popTag();
    }

    xml.popTag();

    xml.saveFile("metadata.xml");
}

//--------------------------------------------------------------
void ofApp::loadXML() {

    xml.loadFile("metadata.xml");

    xml.pushTag("gallery");

    int numMedia =
        xml.getNumTags("media");

    gallery.clear();

    for (int i = 0; i < numMedia; i++) {

        xml.pushTag("media", i);

        string file =
            xml.getValue("file", "");

        float x =
            xml.getValue("x", 0);

        float y =
            xml.getValue("y", 0);

        float lum =
            xml.getValue(
                "meanLuminance",
                0
            );

        float edge =
            xml.getValue(
                "edgeDensity",
                0
            );

        float var =
            xml.getValue(
                "variance",
                0
            );

        GalleryImage img;

        img.load(file, x, y);

        img.luminance = lum;

        img.edgeDensity = edge;

        img.variance = var;

        img.targetX = x;

        img.targetY = y;

        gallery.push_back(img);

        xml.popTag();
    }

    xml.popTag();
}

//--------------------------------------------------------------
float ofApp::getDistance(
    GalleryImage a,
    GalleryImage b
) {

    float dl =
        abs(
            a.luminance
            - b.luminance
        );

    float de =
        abs(
            a.edgeDensity
            - b.edgeDensity
        );

    float dv =
        abs(
            a.variance
            - b.variance
        );

    return
        0.4 * dl
        + 0.3 * de
        + 0.3 * dv;
}

//--------------------------------------------------------------
void ofApp::nextImage() {

    if (gallery.empty()) return;

    activeIndex++;

    if (activeIndex >= gallery.size())
        activeIndex = 0;
}

//--------------------------------------------------------------
void ofApp::prevImage() {

    if (gallery.empty()) return;

    activeIndex--;

    if (activeIndex < 0)
        activeIndex = gallery.size() - 1;
}

//--------------------------------------------------------------
void ofApp::togglePlayPause() {
    isPlaying = !isPlaying;

    if (isPlaying) {
        ambientSound.play();
    } else {
        ambientSound.stop();
    }
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {

    switch (key) {

        case OF_KEY_RIGHT:
            nextImage();
            break;

        case OF_KEY_LEFT:
            prevImage();
            break;

        case ' ':
            togglePlayPause();
            break;

        case 'f':
            fullscreenMode = !fullscreenMode;
            break;
    }
}
