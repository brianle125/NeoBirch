#pragma once

#include <string>
#include <vector>
#include <variant>
#include <memory>
#include <functional>

struct MenuWidget;

struct ButtonWidget {
    int x;
    int y;
    std::string name;
    std::string label;

};

struct SelectWidget {
    int x;
    int y;
    int selectedValue;
    std::vector<std::string> options;
    std::string label;
};

struct SliderWidget {
    int x;
    int y;
    int w;
    int h;
    int value;
    int step;
    int minValue;
    int maxValue;
    std::string label;
    std::function<void(int)> onValueChanged;
};

using Widget = std::variant<ButtonWidget, SelectWidget, SliderWidget,
                             std::unique_ptr<MenuWidget>>;

struct MenuWidget {
    int x = 0;
    int y = 0;
    std::string name;
    std::string label;
    std::vector<Widget> children;
};
