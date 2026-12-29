#pragma once

#include <Arduino.h>

#include "../Display/SmartCubeDisplay.h"

namespace SmartCube
{

enum class MenuItemKind : uint8_t
{
    Display,
    Submenu,
    Choice
};

struct MenuItem
{
    const char *label;
    const char *displayValue;
    MenuItemKind kind;
    const char *const *choices;
    uint8_t choiceCount;
    uint8_t choiceIndex;
};

struct MenuTab
{
    const char *name;
    const MenuItem *items;
    uint8_t itemCount;
    bool interactive;
};

class Menu
{
  public:
    Menu();

    void setTabs(const MenuTab *tabs, uint8_t tabCount);
    void reset();

    void previousTab();
    void nextTab();
    void previousItem();
    void nextItem();
    void previousSubmenuItem();
    void nextSubmenuItem();
    void activate();
    void back();

    void render(Display &display) const;

    bool isShowingItems() const;
    bool isSubmenuOpen() const;
    bool isExitRequested() const;

  private:
    const MenuItem &selectedItem() const;
    void formatItem(const MenuItem &item, char *buffer, size_t bufferSize) const;

    const MenuTab *_tabs;
    uint8_t _tabCount;
    uint8_t _tabIndex;
    uint8_t _itemIndex;
    uint8_t _submenuIndex;
    bool _showingItems;
    bool _submenuOpen;
    bool _exitRequested;
};

} // namespace SmartCube
