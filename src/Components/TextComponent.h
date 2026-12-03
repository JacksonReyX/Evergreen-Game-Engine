

#include <string>

struct TextComponent
{
    std::string filePath_;
    std::string text_;
    int lineNum_;
    int numOfLines_;
    bool active_;

    TextComponent(
        std::string filePath = "",
        int numOfLines = 1,
        std::string text = "",
        int lineNum = 0,
        bool active = false

        ) : filePath_(filePath), numOfLines_(numOfLines), text_(text), lineNum_(lineNum), active_(active)
    {
    }
};
