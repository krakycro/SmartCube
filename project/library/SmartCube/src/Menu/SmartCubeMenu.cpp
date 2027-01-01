#include <stdio.h>

#include "SmartCubeMenu.h"

namespace SmartCube
{

namespace
{

} // namespace

bool MenuItem::matches(MenuItemKind expectedKind, const char *expectedLabel) const
{
    return kind == expectedKind && label != nullptr && expectedLabel != nullptr
           && strcmp(label, expectedLabel) == 0;
}

Menu::Menu()
    : _tabs(nullptr),
      _tabCount(0),
      _changeCallback(nullptr),
      _changeContext(nullptr),
      _tabIndex(0),
      _itemIndex(0),
      _submenuIndex(0),
      _showingItems(false),
      _submenuOpen(false),
      _exitRequested(false),
      _headerVisible{true, true},
      _toastItem(nullptr),
      _toastDismissed(false),
      _choiceToastOpen(false),
      _choiceToastLineCount(0),
      _submenuToastLineCount(0)
{
}

void Menu::setTabs(const MenuTab *tabs, uint8_t tabCount)
{
    _tabs     = tabs;
    _tabCount = tabCount;
    reset();
}

void Menu::setChangeHandler(MenuItemCallback callback, void *context)
{
    _changeCallback = callback;
    _changeContext  = context;
}

void Menu::setHeaderVisible(bool text, bool line)
{
    _headerVisible[0] = text;
    _headerVisible[1] = line;
}

void Menu::showItems()
{
    _showingItems = true;
}

void Menu::reset()
{
    _tabIndex              = 0;
    _itemIndex             = 0;
    _submenuIndex          = 0;
    _showingItems          = false;
    _submenuOpen           = false;
    _exitRequested         = false;
    _toastItem             = nullptr;
    _toastDismissed        = false;
    _choiceToastOpen       = false;
    _choiceToastLineCount  = 0;
    _submenuToastLineCount = 0;
}

void Menu::previousTab()
{
    if (_tabCount == 0)
    {
        return;
    }
    _tabIndex = (_tabIndex + _tabCount - 1) % _tabCount;
    clearToast();
}

void Menu::nextTab()
{
    if (_tabCount == 0)
    {
        return;
    }
    _tabIndex = (_tabIndex + 1) % _tabCount;
    clearToast();
}

void Menu::previousItem()
{
    if (_tabs == nullptr || _tabCount == 0)
    {
        return;
    }
    const uint8_t itemCount = _tabs[_tabIndex].itemCount;
    if (itemCount == 0)
    {
        return;
    }
    if (_choiceToastOpen)
    {
        MenuItem &item = const_cast<MenuItem &>(selectedItem());
        if (item.choiceCount > 0)
        {
            item.choiceIndex = (item.choiceIndex + item.choiceCount - 1) % item.choiceCount;
        }
        return;
    }
    _itemIndex = (_itemIndex + itemCount - 1) % itemCount;
    clearToast();
}

void Menu::nextItem()
{
    if (_tabs == nullptr || _tabCount == 0)
    {
        return;
    }
    const uint8_t itemCount = _tabs[_tabIndex].itemCount;
    if (itemCount == 0)
    {
        return;
    }
    if (_choiceToastOpen)
    {
        MenuItem &item = const_cast<MenuItem &>(selectedItem());
        if (item.choiceCount > 0)
        {
            item.choiceIndex = (item.choiceIndex + 1) % item.choiceCount;
        }
        return;
    }
    _itemIndex = (_itemIndex + 1) % itemCount;
    clearToast();
}

void Menu::previousSubmenuItem()
{
    if (_submenuOpen)
    {
        _submenuIndex = (_submenuIndex + 1) % 2;
    }
}

void Menu::nextSubmenuItem()
{
    if (_submenuOpen)
    {
        _submenuIndex = (_submenuIndex + 1) % 2;
    }
}

void Menu::activate()
{
    if (_tabs == nullptr || _tabCount == 0)
    {
        return;
    }
    if (!_showingItems)
    {
        _showingItems = true;
        if (_tabs[_tabIndex].exitOnMiddle && _tabs[_tabIndex].itemCount <= SmartCubeConfig::MenuVisibleItemCount)
        {
            _exitRequested = true;
        }
        return;
    }
    if (_submenuOpen)
    {
        if (_submenuIndex == 0 && _changeCallback != nullptr)
        {
            _changeCallback(selectedItem(), _changeContext);
        }
        _submenuOpen = false;
        clearToast();
        return;
    }
    if (_choiceToastOpen)
    {
        const MenuItem &item = selectedItem();
        if (_changeCallback != nullptr)
        {
            _changeCallback(item, _changeContext);
        }
        _choiceToastOpen = false;
        clearToast();
        return;
    }

    MenuItem &item = const_cast<MenuItem &>(selectedItem());
    if (item.kind == MenuItemKind::Choice)
    {
        if (item.choices == nullptr || item.choiceCount == 0)
        {
            return;
        }
        if (item.choiceCount > 4)
        {
            item.choiceIndex = (item.choiceIndex + 1) % item.choiceCount;
            if (_changeCallback != nullptr)
            {
                _changeCallback(item, _changeContext);
            }
        }
        else
        {
            _choiceToastOpen = item.choiceCount > 0;
        }
    }
    else if (item.kind == MenuItemKind::Confirm)
    {
        _submenuOpen  = true;
        _submenuIndex = 0;
    }
    else if (item.kind == MenuItemKind::Back)
    {
        _showingItems = false;
    }
    else if (item.kind == MenuItemKind::Display)
    {
        if (item.choices != nullptr)
        {
            if (_toastItem == &item)
            {
                clearToast();
            }
            else
            {
                _toastItem = &item;
            }
        }
        else if (_changeCallback != nullptr)
        {
            _changeCallback(item, _changeContext);
        }
        else
        {
            _showingItems = false;
        }
    }
    else
    {
        _showingItems = false;
    }
}

void Menu::back(bool exit)
{
    clearToast();
    if (_choiceToastOpen)
    {
        _choiceToastOpen = false;
        return;
    }
    if (!exit && _submenuOpen)
    {
        _submenuOpen = false;
    }
    else if (!exit && _showingItems)
    {
        _showingItems = false;
    }
    else
    {
        _exitRequested = true;
    }
}

void Menu::render(Display &display) const
{
    if (_tabs == nullptr || _tabCount == 0)
    {
        return;
    }

    const MenuTab &tab = _tabs[_tabIndex];
    if (_submenuOpen)
    {
        prepareSubmenuToast(_submenuIndex);
        display.showToast(_submenuToastLinePointers, _submenuToastLineCount, TextAlign::Left, ToastPosition::Center, 0);
    }
    if (_choiceToastOpen)
    {
        const MenuItem &item = selectedItem();
        if (item.choices == nullptr || item.choiceCount == 0)
        {
            _choiceToastOpen = false;
            clearToast();
            return;
        }
        prepareChoiceToast(item.choices, item.choiceCount, item.choiceIndex);
        display.showToast(_choiceToastLinePointers, _choiceToastLineCount, TextAlign::Left, ToastPosition::Center, 0);
    }
    if (_toastItem != nullptr)
    {
        showToast(display, *_toastItem);
    }
    else if (_toastDismissed)
    {
        display.clearToast();
        _toastDismissed = false;
    }

    if (_headerVisible[0])
    {
        const char *header = tab.name != nullptr ? tab.name : selectedItem().label;
        display.drawText(6, 1, header, false);

        if (!tab.iconMode)
        {

            for (uint8_t i = 0; i < _tabCount; ++i)
            {
                const int16_t indicatorX =
                    SmartCubeConfig::ScreenWidth
                    - SmartCubeConfig::MenuTabIndicatorGap
                    - (_tabCount - i) * (SmartCubeConfig::MenuTabIndicatorSize + SmartCubeConfig::MenuTabIndicatorGap);
                display.drawRect(indicatorX, 2, SmartCubeConfig::MenuTabIndicatorSize,
                                 SmartCubeConfig::MenuTabIndicatorSize, SSD1306_WHITE);
                if (i == _tabIndex)
                {
                    display.fillRect(indicatorX + 1, 3, SmartCubeConfig::MenuTabIndicatorSize - 2,
                                     SmartCubeConfig::MenuTabIndicatorSize - 2, SSD1306_WHITE);
                }
            }
        }
    }
    if (_headerVisible[1])
    {
        display.drawHorizontalLine(0, 10, SmartCubeConfig::ScreenWidth, SSD1306_WHITE);
    }

    if (tab.iconMode)
    {
        uint8_t iconStart   = (SmartCubeConfig::ScreenWidth / tab.itemCount) / 3;
        uint8_t iconSpacing = (SmartCubeConfig::ScreenWidth / tab.itemCount);
        display.drawHorizontalLine(0, 50, SmartCubeConfig::ScreenWidth, SSD1306_WHITE, HorizontalLineStyle::Dotted);
        for (uint8_t i = 0; i < tab.itemCount; ++i)
        {
            if (tab.items[i].icon != nullptr)
            {
                display.drawIcon(iconStart + i * iconSpacing, 54, *tab.items[i].icon, i == _itemIndex);
            }
        }
        return;
    }

    bool itemChange = false;
    bool itemToast  = false;
    {
        const uint8_t chunkIndex = _showingItems ? _itemIndex / SmartCubeConfig::MenuVisibleItemCount : 0;
        const uint8_t chunkStart = chunkIndex * SmartCubeConfig::MenuVisibleItemCount;
        const uint8_t remaining  = tab.itemCount - chunkStart;
        const uint8_t visibleCount =
            remaining < SmartCubeConfig::MenuVisibleItemCount ? remaining : SmartCubeConfig::MenuVisibleItemCount;
        char itemText[32];

        if (!_showingItems)
        {
            display.drawRect(2, 4, 2, 2, SSD1306_WHITE);
        }

        for (uint8_t i = 0; i < visibleCount; ++i)
        {
            const uint8_t itemIndex = chunkStart + i;
            if (tab.items[itemIndex].kind == MenuItemKind::Choice || tab.items[itemIndex].kind == MenuItemKind::Confirm)
            {
                if (itemIndex == _itemIndex)
                {
                    itemChange = true;
                }
            }
            if ((tab.items[itemIndex].kind == MenuItemKind::Display) && (tab.items[itemIndex].choices != nullptr))
            {
                if (itemIndex == _itemIndex)
                {
                    itemToast = true;
                }
                formatItem(tab.items[itemIndex], itemText, sizeof(itemText), true);
            }
            else
            {
                formatItem(tab.items[itemIndex], itemText, sizeof(itemText));
            }
            display.drawText(4, 15 + i * 10, itemText, _showingItems && itemIndex == _itemIndex);
        }

        const uint8_t chunkCount =
            (tab.itemCount + SmartCubeConfig::MenuVisibleItemCount - 1) / SmartCubeConfig::MenuVisibleItemCount;
        if (chunkCount > 1)
        {
            uint8_t arrowX = 2;
            uint8_t arrowY = SmartCubeConfig::ScreenHeight - 7;
            display.drawHorizontalLine(arrowX + 2, arrowY, 5, SSD1306_WHITE);
            display.drawPixel(arrowX + 3, arrowY + 1, SSD1306_WHITE);
            display.drawPixel(arrowX + 4, arrowY + 1, SSD1306_WHITE);
            display.drawPixel(arrowX + 5, arrowY + 1, SSD1306_WHITE);
            display.drawPixel(arrowX + 4, arrowY + 2, SSD1306_WHITE);

            arrowX += 8;
            arrowY  = SmartCubeConfig::ScreenHeight - 5;
            display.drawHorizontalLine(arrowX + 2, arrowY, 5, SSD1306_WHITE);
            display.drawPixel(arrowX + 3, arrowY - 1, SSD1306_WHITE);
            display.drawPixel(arrowX + 4, arrowY - 1, SSD1306_WHITE);
            display.drawPixel(arrowX + 5, arrowY - 1, SSD1306_WHITE);
            display.drawPixel(arrowX + 4, arrowY - 2, SSD1306_WHITE);
        }
    }

    const char *hint = _submenuOpen || _choiceToastOpen ? "M: select"
                       : _showingItems && itemChange    ? "M: change"
                       : _showingItems && !itemToast    ? "M: return"
                                                        : "M: open";
    display.drawText(SmartCubeConfig::ScreenWidth - 4, 55, hint, false, TextAlign::Right);
}

bool Menu::isShowingItems() const
{
    return _showingItems;
}

bool Menu::isSubmenuOpen() const
{
    return _submenuOpen;
}

bool Menu::isExitRequested() const
{
    return _exitRequested;
}

const MenuItem &Menu::selectedItem() const
{
    return _tabs[_tabIndex].items[_itemIndex];
}

void Menu::clearToast() const
{
    _toastItem      = nullptr;
    _toastDismissed = true;
}

void Menu::showToast(Display &display, const MenuItem &item) const
{
    // Toast text is assembled from the item choices so a MenuItem can carry
    // several related details without requiring a second display callback.
    display.showToast(item.choices, item.choiceCount, TextAlign::Left, ToastPosition::Right, 0UL);
    _toastDismissed = false;
}

void Menu::prepareChoiceToast(const char *const *choices, uint8_t choiceCount, uint8_t selectedIndex) const
{
    if (choices == nullptr || choiceCount == 0)
    {
        _choiceToastLineCount = 0;
        return;
    }
    _choiceToastLineCount = choiceCount < 4 ? choiceCount : 4;
    for (uint8_t i = 0; i < _choiceToastLineCount; ++i)
    {
        snprintf(_choiceToastLines[i], sizeof(_choiceToastLines[i]), "%s%s", i == selectedIndex ? "> " : "  ",
                 choices[i] != nullptr ? choices[i] : "");
        _choiceToastLinePointers[i] = _choiceToastLines[i];
    }
}

void Menu::prepareSubmenuToast(uint8_t selectedIndex) const
{
    static const char *const submenuItems[] = {"Yes", "No"};
    snprintf(_submenuToastLines[0], sizeof(_submenuToastLines[0]), "Are you sure?");
    _submenuToastLinePointers[0] = _submenuToastLines[0];
    snprintf(_submenuToastLines[1], sizeof(_submenuToastLines[1]), "%s%s %s%s", selectedIndex == 0 ? "> " : "  ",
             submenuItems[0], selectedIndex == 1 ? "> " : "  ", submenuItems[1]);
    _submenuToastLinePointers[1] = _submenuToastLines[1];
    _submenuToastLineCount       = 2;
}

void Menu::formatItem(const MenuItem &item, char *buffer, size_t bufferSize, bool extra) const
{
    char formattedText[32];
    const char *addExtra = extra ? "+" : "";
    if (item.kind == MenuItemKind::Choice)
    {
        snprintf(formattedText, sizeof(formattedText), "%s: %s %s", item.label,
                 item.choices != nullptr && item.choiceCount > 0 ? item.choices[item.choiceIndex % item.choiceCount]
                                                                 : "",
                 addExtra);
    }
    else if (item.kind == MenuItemKind::Confirm)
    {
        snprintf(formattedText, sizeof(formattedText), "> %s", item.label);
    }
    else if (item.kind == MenuItemKind::Back)
    {
        snprintf(formattedText, sizeof(formattedText), "< %s", item.label);
    }
    else
    {
        snprintf(formattedText, sizeof(formattedText), "%s: %s %s", item.label,
                 item.displayValue != nullptr ? item.displayValue : "", addExtra);
    }

    const size_t formattedLength = strlen(formattedText);
    if (formattedLength <= SmartCubeConfig::MenuTextMaxLength)
    {
        snprintf(buffer, bufferSize, "%s", formattedText);
        return;
    }

    snprintf(buffer, bufferSize, "%.*s...", static_cast<int>(SmartCubeConfig::MenuTextMaxLength - 3), formattedText);
}

} // namespace SmartCube
