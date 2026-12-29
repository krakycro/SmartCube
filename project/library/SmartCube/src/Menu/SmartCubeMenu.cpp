#include <stdio.h>

#include "SmartCubeMenu.h"

namespace SmartCube
{

namespace
{

constexpr uint8_t VisibleItemCount  = 4;
constexpr uint8_t TabIndicatorSize  = 5;
constexpr uint8_t TabIndicatorGap   = 2;
constexpr uint8_t MenuTextMaxLength = 20;
constexpr uint8_t IconSpacing       = 40;
constexpr uint8_t IconAreaStart     = 28;

} // namespace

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
      _headerVisible(true)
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

void Menu::setHeaderVisible(bool visible)
{
    _headerVisible = visible;
}

void Menu::showItems()
{
    _showingItems = true;
}

void Menu::reset()
{
    _tabIndex      = 0;
    _itemIndex     = 0;
    _submenuIndex  = 0;
    _showingItems  = false;
    _submenuOpen   = false;
    _exitRequested = false;
}

void Menu::previousTab()
{
    if (_tabCount == 0)
    {
        return;
    }
    _tabIndex = (_tabIndex + _tabCount - 1) % _tabCount;
}

void Menu::nextTab()
{
    if (_tabCount == 0)
    {
        return;
    }
    _tabIndex = (_tabIndex + 1) % _tabCount;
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
    _itemIndex = (_itemIndex + itemCount - 1) % itemCount;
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
    _itemIndex = (_itemIndex + 1) % itemCount;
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
        if (_tabs[_tabIndex].exitOnMiddle && _tabs[_tabIndex].itemCount <= VisibleItemCount)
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
        return;
    }

    MenuItem &item = const_cast<MenuItem &>(selectedItem());
    if (item.kind == MenuItemKind::Choice)
    {
        if (item.choiceCount > 0)
        {
            item.choiceIndex = (item.choiceIndex + 1) % item.choiceCount;
            if (_changeCallback != nullptr)
            {
                _changeCallback(item, _changeContext);
            }
        }
    }
    else if (item.kind == MenuItemKind::Submenu)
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
        if (_changeCallback != nullptr)
        {
            _changeCallback(item, _changeContext);
        }
        if (!_tabs[_tabIndex].interactive)
        {
            _showingItems = false;
        }
    }
    else if (!_tabs[_tabIndex].interactive)
    {
        _showingItems = false;
    }
}

void Menu::back()
{
    if (_submenuOpen)
    {
        _submenuOpen = false;
    }
    else if (_showingItems)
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
    if (_headerVisible)
    {
        display.drawText(4, 2, tab.name, false);

        for (uint8_t i = 0; i < _tabCount; ++i)
        {
            const int16_t indicatorX =
                SmartCubeConfig::ScreenWidth - TabIndicatorGap -
                (_tabCount - i) * (TabIndicatorSize + TabIndicatorGap);
            display.drawRect(indicatorX, 2, TabIndicatorSize, TabIndicatorSize, SSD1306_WHITE);
            if (i == _tabIndex)
            {
                display.fillRect(indicatorX + 1, 3, TabIndicatorSize - 2, TabIndicatorSize - 2, SSD1306_WHITE);
            }
        }
        display.drawLine(0, 12, SmartCubeConfig::ScreenWidth - 1, 12, SSD1306_WHITE);
    }

    if (tab.iconMode)
    {
        display.drawLine(0, 52, SmartCubeConfig::ScreenWidth - 1, 52, SSD1306_WHITE);
        for (uint8_t i = 0; i < tab.itemCount; ++i)
        {
            if (tab.items[i].icon != nullptr)
            {
                display.drawIcon(IconAreaStart + i * IconSpacing, 54, *tab.items[i].icon,
                                 i == _itemIndex);
            }
        }
        return;
    }

    if (_submenuOpen)
    {
        display.drawText(4, 15, "Choose action", false);
        const char *const submenuItems[] = {"Confirm", "Back"};
        for (uint8_t i = 0; i < 2; ++i)
        {
            display.drawText(4, 25 + i * 10, submenuItems[i], i == _submenuIndex);
        }
    }
    else
    {
        const uint8_t chunkIndex   = _showingItems ? _itemIndex / VisibleItemCount : 0;
        const uint8_t chunkStart   = chunkIndex * VisibleItemCount;
        const uint8_t remaining    = tab.itemCount - chunkStart;
        const uint8_t visibleCount = remaining < VisibleItemCount ? remaining : VisibleItemCount;
        char itemText[32];

        for (uint8_t i = 0; i < visibleCount; ++i)
        {
            const uint8_t itemIndex = chunkStart + i;
            formatItem(tab.items[itemIndex], itemText, sizeof(itemText));
            display.drawText(4, 15 + i * 10, itemText, _showingItems && itemIndex == _itemIndex);
        }

        const uint8_t chunkCount = (tab.itemCount + VisibleItemCount - 1) / VisibleItemCount;
        if (chunkCount > 1)
        {
            const uint8_t arrowX = 2;
            const uint8_t arrowY = SmartCubeConfig::ScreenHeight - 7;
            display.drawLine(arrowX + 2, arrowY, arrowX + 6, arrowY, SSD1306_WHITE);
            display.drawPixel(arrowX + 3, arrowY + 1, SSD1306_WHITE);
            display.drawPixel(arrowX + 4, arrowY + 1, SSD1306_WHITE);
            display.drawPixel(arrowX + 5, arrowY + 1, SSD1306_WHITE);
            display.drawPixel(arrowX + 4, arrowY + 2, SSD1306_WHITE);
        }
    }

    const char *hint = _submenuOpen                       ? "M: select"
                       : _showingItems && tab.interactive ? "M: change"
                       : _showingItems                    ? "M: return"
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

void Menu::formatItem(const MenuItem &item, char *buffer, size_t bufferSize) const
{
    char formattedText[32];
    if (item.kind == MenuItemKind::Choice)
    {
        snprintf(formattedText, sizeof(formattedText), "%s: %s", item.label,
                 item.choiceCount > 0 ? item.choices[item.choiceIndex % item.choiceCount] : "");
    }
    else if (item.kind == MenuItemKind::Submenu)
    {
        snprintf(formattedText, sizeof(formattedText), "%s >", item.label);
    }
    else if (item.kind == MenuItemKind::Back)
    {
        snprintf(formattedText, sizeof(formattedText), "%s <", item.label);
    }
    else
    {
        snprintf(formattedText, sizeof(formattedText), "%s: %s", item.label, item.displayValue);
    }

    const size_t formattedLength = strlen(formattedText);
    if (formattedLength <= MenuTextMaxLength)
    {
        snprintf(buffer, bufferSize, "%s", formattedText);
        return;
    }

    snprintf(buffer, bufferSize, "%.*s...", static_cast<int>(MenuTextMaxLength - 3), formattedText);
}

} // namespace SmartCube
