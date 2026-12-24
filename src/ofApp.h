#pragma once

#include <string>
#include "ofMain.h"

// Main application class for the Country Facts interface.
class ofApp : public ofBaseApp {
public:
    // Sets up the window and draws the interface.
    void setup() override;
    void update() override;
    void draw() override;
    void exit() override;

    // Handles keyboard input in the country search field.
    void keyPressed(int key) override;
    void keyReleased(int key) override;

    // Handles mouse, window and drag events.
    void mouseMoved(int x, int y) override;
    void mouseDragged(int x, int y, int button) override;
    void mousePressed(int x, int y, int button) override;
    void mouseReleased(int x, int y, int button) override;
    void mouseScrolled(int x, int y, float scrollX, float scrollY) override;
    void mouseEntered(int x, int y) override;
    void mouseExited(int x, int y) override;
    void windowResized(int w, int h) override;
    void dragEvent(ofDragInfo dragInfo) override;
    void gotMessage(ofMessage msg) override;

private:
    // Searches the API using the country name entered by the user.
    void searchCountry();

    // Stores the text typed into the search field.
    std::string countryInput;

    // Tracks whether the search field is active for keyboard input.
    bool inputActive = false;

    // Country details displayed in the result cards.
    std::string countryName;
    std::string capital;
    std::string population;
    std::string currency;
    std::string region;
    std::string languages;

    // Displays input or API request feedback.
    std::string statusMessage;

    // Holds the country's flag image loaded from the API.
    ofImage flagImage;
};