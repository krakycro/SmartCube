#pragma once

#include <Arduino.h>

#include "../Display/SmartCubeDisplay.h"
#include "../Settings/SmartCubePersistentDataStore.h"

#define SIZEOF(LIST) (sizeof(LIST) / sizeof(LIST[0]))

namespace SmartCube
{

enum class MenuItemKind : uint8_t
{
    Display,
    Confirm,
    Choice,
    Back
};

enum class MenuItemAction : uint8_t
{
    None,
    Reset,
    Save
};

struct MenuItem
{
    const char *label;
    const char *displayValue;
    MenuItemKind kind;
    const char *const *choices;
    uint8_t choiceCount;
    uint8_t choiceIndex;
    const bool (*icon)[SmartCubeConfig::TextBoxHeight][SmartCubeConfig::TextBoxWidth];
    PersistentFieldId persistentField = PersistentFieldId::None;
    MenuItemAction action             = MenuItemAction::None;

    bool matches(MenuItemKind expectedKind, const char *expectedLabel) const;
};

using MenuItemCallback = void (*)(const MenuItem &item, void *context);

struct MenuTab
{
    const char *name;
    const MenuItem *items;
    uint8_t itemCount;
    bool iconMode;
    bool exitOnMiddle;
};

class Menu
{
  public:
    Menu();

    void setTabs(const MenuTab *tabs, uint8_t tabCount);
    void setChangeHandler(MenuItemCallback callback, void *context = nullptr);
    void setHeaderVisible(bool text, bool line);
    void showItems();
    void reset();

    void previousTab();
    void nextTab();
    void previousItem();
    void nextItem();
    void previousSubmenuItem();
    void nextSubmenuItem();
    void activate();
    void back(bool exit = false);

    void render(Display &display) const;

    bool isShowingItems() const;
    bool isSubmenuOpen() const;
    bool isExitRequested() const;

  private:
    const MenuItem &selectedItem() const;
    void formatItem(const MenuItem &item, char *buffer, size_t bufferSize, bool extra = false) const;
    void clearToast() const;
    void showToast(Display &display, const MenuItem &item) const;
    void prepareChoiceToast(const char *const *choices, uint8_t choiceCount, uint8_t selectedIndex) const;
    void prepareSubmenuToast(uint8_t selectedIndex) const;

    const MenuTab *_tabs;
    uint8_t _tabCount;
    MenuItemCallback _changeCallback;
    void *_changeContext;
    uint8_t _tabIndex;
    uint8_t _itemIndex;
    uint8_t _submenuIndex;
    bool _showingItems;
    bool _submenuOpen;
    bool _exitRequested;
    bool _headerVisible[2];

    mutable const MenuItem *_toastItem;
    mutable bool _toastDismissed;
    mutable bool _choiceToastOpen;
    mutable char _choiceToastLines[4][24];
    mutable const char *_choiceToastLinePointers[4];
    mutable uint8_t _choiceToastLineCount;
    mutable char _submenuToastLines[3][24];
    mutable const char *_submenuToastLinePointers[3];
    mutable uint8_t _submenuToastLineCount;
};

} // namespace SmartCube
