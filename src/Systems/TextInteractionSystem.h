#pragma once
#import "raylib.h"
#include "raylib-cpp.hpp"
#include "../ECS/ECS.h"
#include "../Components/TextComponent.h"
#include "Events/KeyPressedEvent.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>


class TextInteractionSystem : public System {
    private:
        raylib::Rectangle textboxRect = raylib::Rectangle(600, 700, 200, 100);
        std::string currentText;

    public: TextInteractionSystem() {
        requiredComponent<TextComponent>();

    }

    void subscribeToEvents(std::unique_ptr<EventBus>& event_bus) {
        event_bus->subscribeToEvent<KeyPressedEvent>(this, &TextInteractionSystem::update);
    }

    //function loops through the text file and changes the current text with the I key
    void update(KeyPressedEvent& keyPressedEvent ) {
        if (GetKeyPressed() == KEY_I) {
            Logger::Log("Interaction");
            *keyPressedEvent.gameState_ = Text;
            Logger::Log("Game State Changed: Text Mode");
            for (auto entity : getSystemEntities()) {
                auto textComponent = entity.getComponent<TextComponent>();

                //Loads in the file once whenever it's first prompted
                if (textComponent.lineNum_ <= 0) {
                    std::string filePath = entity.getComponent<TextComponent>().filePath_;

                    std::ifstream file(filePath);

                    //check if file is open
                    if (!file.is_open()) {
                       Logger::Log("Couldn't open file");
                    }
                    else{
                        Logger::Log("File opened successfully");
                        // stream the buffer into an output stream
                        std::ostringstream buffer;
                        buffer << file.rdbuf();

                        // Extract the string
                        entity.getComponent<TextComponent>().text_ = buffer.str();
                        entity.getComponent<TextComponent>().lineNum_ = 1;

                        currentText = entity.getComponent<TextComponent>().text_;
                        currentText = currentText.substr(0, currentText.find('\n'));
                        //clears that line from the string and replaces it with the next line
                        entity.getComponent<TextComponent>().text_ = entity.getComponent<TextComponent>().text_.substr(entity.getComponent<TextComponent>().text_.find('\n') + 1);
                        entity.getComponent<TextComponent>().lineNum_++;

                      }
                }
                //Condition for every press after the first one, doesn't load file just displays text and moves through lines of the string
                else {
                    //reads in and displays the first line of current text
                    currentText = entity.getComponent<TextComponent>().text_;
                    currentText = currentText.substr(0, currentText.find('\n'));

                    //clears that line from the string and replaces it with the next line

                    entity.getComponent<TextComponent>().text_ =  entity.getComponent<TextComponent>().text_.substr( entity.getComponent<TextComponent>().text_.find('\n') + 1);
                    entity.getComponent<TextComponent>().lineNum_++;

                    //resets num of lines and closes text box when it gets to the end of the file
                    if (textComponent.lineNum_ == textComponent.numOfLines_) {
                        entity.getComponent<TextComponent>().lineNum_ = 0;
                        entity.getComponent<TextComponent>().text_ = "";
                        currentText = "";
                        *keyPressedEvent.gameState_ = GameMode;
                    }
                }
                break;
            }
        }
    }

    void renderTextBox(raylib::Camera2D* camera) {

        DrawRectangle(camera->GetTarget().x, camera->GetTarget().y + 50 , textboxRect.width, textboxRect.height, raylib::Color::White());
        raylib::DrawText(currentText, camera->GetTarget().x, camera->GetTarget().y + 50, 12, raylib::Color::Black());
    }


};