#include "ofApp.h"
#include <cstdlib>

//--------------------------------------------------------------
void ofApp::setup(){
    ofSetWindowTitle("Country Facts");
    ofBackground(82, 45, 60);
}


//--------------------------------------------------------------
void ofApp::update(){

}

// Draw the title, country input field, and search button.
void ofApp::draw(){
    ofSetColor(38, 76, 60);
    ofDrawRectangle(0, 0, ofGetWidth(), 100);

    ofSetColor(255, 255, 245);
    ofDrawBitmapString("COUNTRY FACTS", 40, 45);
    ofDrawBitmapString("Explore countries around the world", 40, 72);

    ofSetColor(255);
    ofDrawRectangle(40, 140, 600, 50);

    if(countryInput.empty() && !inputActive){
        ofSetColor(120);
        ofDrawBitmapString("Enter a country name", 55, 170);
    } else {
        ofSetColor(38, 55, 45);
        ofDrawBitmapString(countryInput, 55, 170);

        if(inputActive && (ofGetFrameNum() / 15) % 2 == 0){
            int cursorX = 57 + static_cast<int>(countryInput.length()) * 8;
            ofDrawLine(cursorX, 157, cursorX, 175);
        }
    }

    ofSetColor(38, 76, 60);
    ofDrawRectangle(660, 140, 140, 50);
    ofSetColor(255);
    ofDrawBitmapString("SEARCH", 704, 170);

    if(!statusMessage.empty()){
        ofSetColor(170, 65, 45);
        ofDrawBitmapString(statusMessage, 40, 225);
    }

    if(!countryName.empty()){
        ofSetColor(255);
        ofDrawRectangle(40, 240, 745, 105);

        ofSetColor(190, 110, 70);
        ofDrawRectangle(40, 240, 7, 105);

        if(flagImage.isAllocated()){
            float scale = 100.0f / flagImage.getWidth();
            ofSetColor(247, 244, 235);
            ofDrawRectangle(60, 258, 100, 65);

            if(flagImage.getHeight() * scale > 65){
                scale = 65.0f / flagImage.getHeight();
            }

            ofSetColor(255);
            flagImage.draw(
                60,
                258,
                flagImage.getWidth() * scale,
                flagImage.getHeight() * scale
            );
        }

        ofSetColor(105, 115, 95);
        ofDrawBitmapString("COUNTRY", 185, 278);
        ofSetColor(38, 76, 60);
        ofDrawBitmapString(countryName, 185, 310);

        ofSetColor(255);
        ofDrawRectangle(40, 370, 235, 120);
        ofSetColor(38, 76, 60);
        ofDrawRectangle(40, 370, 235, 6);
        ofSetColor(105, 115, 95);
        ofDrawBitmapString("CAPITAL", 58, 405);
        ofSetColor(38, 76, 60);
        ofDrawBitmapString(capital, 58, 445);

        ofSetColor(255);
        ofDrawRectangle(295, 370, 235, 120);
        ofSetColor(190, 110, 70);
        ofDrawRectangle(295, 370, 235, 6);
        ofSetColor(105, 115, 95);
        ofDrawBitmapString("POPULATION", 313, 405);
        ofSetColor(38, 76, 60);
        ofDrawBitmapString(population, 313, 445);

        ofSetColor(255);
        ofDrawRectangle(550, 370, 235, 120);
        ofSetColor(38, 76, 60);
        ofDrawRectangle(550, 370, 235, 6);
        ofSetColor(105, 115, 95);
        ofDrawBitmapString("CURRENCY", 568, 405);
        ofSetColor(38, 76, 60);
        ofDrawBitmapString(currency, 568, 445);
        ofSetColor(255);

        ofDrawRectangle(40, 510, 360, 120);
        ofSetColor(38, 76, 60);
        ofDrawRectangle(40, 510, 360, 6);
        ofSetColor(105, 115, 95);
        ofDrawBitmapString("REGION", 58, 545);
        ofSetColor(38, 76, 60);
        ofDrawBitmapString(region, 58, 585);

        ofSetColor(255);
        ofDrawRectangle(420, 510, 360, 120);
        ofSetColor(190, 110, 70);
        ofDrawRectangle(420, 510, 360, 6);
        ofSetColor(105, 115, 95);
        ofDrawBitmapString("LANGUAGES", 438, 545); 
        ofSetColor(38, 76, 60);
        ofDrawBitmapString(languages, 438, 585);
    }
}
//--------------------------------------------------------------
void ofApp::exit(){

}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){
    if(!inputActive){
        return;
    }

    if(key == OF_KEY_BACKSPACE){
        if(!countryInput.empty()){
            countryInput.pop_back();
        }
    } else if(key >= 32 && key <= 126){
        countryInput += static_cast<char>(key);
    }
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){
    if(button != OF_MOUSE_BUTTON_LEFT){
        return;
    }

    if(x >= 40 && x <= 640 && y >= 140 && y <= 190){
        inputActive = true;
        countryInput.clear();
        statusMessage.clear();
        return;
    }

    inputActive = false;

    if(x >= 660 && x <= 800 && y >= 140 && y <= 190){
        searchCountry();
    }
}

void ofApp::searchCountry(){
    if(countryInput.empty()){
        statusMessage = "Enter a country name first.";
        return;
    }

    const char* apiKey = std::getenv("RESTCOUNTRIES_API_KEY");
    if(apiKey == nullptr || std::string(apiKey).empty()){
        statusMessage = "API key is missing. Set RESTCOUNTRIES_API_KEY.";
        return;
    }

    std::string encodedName;
    for(char character : countryInput){
        if(character == ' '){
            encodedName += "%20";
        } else {
            encodedName += character;
        }
    }

    // AI assistance: ChatGPT helped adapt this request to REST Countries v5.
    // Prompt: "Update the country lookup to use the authenticated v5 API."
    std::string url =
    "https://api.restcountries.com/countries/v5/names.common/" + encodedName;

    ofHttpRequest request(url, "country_search");
    request.headers["Authorization"] = "Bearer " + std::string(apiKey);
    request.timeoutSeconds = 15;

    ofURLFileLoader loader;
    ofHttpResponse response = loader.handleRequest(request);

    if(response.status != 200){
        countryName.clear();
        capital.clear();
        population.clear();
        currency.clear();
        statusMessage = "Country request failed. Check the API key and connection.";
        return;
    }

    ofJson results = ofJson::parse(response.data.getText(), nullptr, false);

    if(results.is_discarded() ||
       !results.contains("data") ||
       !results["data"].is_object() ||
       !results["data"].contains("objects") ||
       !results["data"]["objects"].is_array() ||
       results["data"]["objects"].empty()){
        countryName.clear();
        capital.clear();
        population.clear();
        currency.clear();
        statusMessage = "No country data was returned.";
        return;
    }

    const ofJson& country = results["data"]["objects"][0];

    flagImage.clear();

if(country.contains("flag") &&
   country["flag"].is_object() &&
   country["flag"].contains("url_png") &&
   country["flag"]["url_png"].is_string()){
    flagImage.load(country["flag"]["url_png"].get<std::string>());
}

    countryName = countryInput;
    if(country.contains("names") &&
       country["names"].is_object() &&
       country["names"].contains("common") &&
       country["names"]["common"].is_string()){
        countryName = country["names"]["common"].get<std::string>();
    }

    capital = "Not available";
    if(country.contains("capitals") &&
       country["capitals"].is_array() &&
       !country["capitals"].empty() &&
       country["capitals"][0].is_object() &&
       country["capitals"][0].contains("name") &&
       country["capitals"][0]["name"].is_string()){
        capital = country["capitals"][0]["name"].get<std::string>();
    }

    population = "Not available";
    if(country.contains("population") &&
       country["population"].is_number()){
        long long populationValue = country["population"].get<long long>();
        std::string digits = ofToString(populationValue);
        population.clear();

        for(std::size_t i = 0; i < digits.size(); ++i){
            if(i > 0 && (digits.size() - i) % 3 == 0){
                population += ",";
                }
                population += digits[i];
                }
    }

    currency = "Not available";
    if(country.contains("currencies") &&
    country["currencies"].is_array() &&
    !country["currencies"].empty()){
    const ofJson& firstCurrency = country["currencies"][0];

    if(firstCurrency.is_object() &&
       firstCurrency.contains("code") &&
       firstCurrency["code"].is_string()){
        currency = firstCurrency["code"].get<std::string>();

        if(firstCurrency.contains("name") &&
           firstCurrency["name"].is_string()){
            currency += " (" +
                firstCurrency["name"].get<std::string>() + ")";
        }
    }
}
region = "Not available";
if(country.contains("region") && country["region"].is_string()){
    region = country["region"].get<std::string>();
}

languages = "Not available";
if(country.contains("languages") && country["languages"].is_array()){
    std::string languageList;
    int count = 0;

    for(const auto& language : country["languages"]){
        if(language.is_object() &&
           language.contains("name") &&
           language["name"].is_string()){
            if(!languageList.empty()){
                languageList += ", ";
            }

            languageList += language["name"].get<std::string>();
            count++;

            if(count == 3){
                break;
            }
        }
    }

    if(!languageList.empty()){
        if(static_cast<int>(country["languages"].size()) > count){
            languageList += ", ...";
        }
        languages = languageList;
    }
}
    statusMessage.clear();
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseScrolled(int x, int y, float scrollX, float scrollY){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}
