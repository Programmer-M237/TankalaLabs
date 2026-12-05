// labtheme.h
// Visual language of the lab: pale engineering graph paper, windows in deep
// pine ink, and a single pen-red accent reserved for the close button.
#pragma once
#include <QColor>
#include <QString>

namespace LabTheme {

// Paper and grid (canvas)
inline const QColor paper      {0xE7, 0xEE, 0xE4};
inline const QColor gridMinor  {0xD6, 0xE1, 0xD2};
inline const QColor gridMajor  {0xBE, 0xCD, 0xB9};

// Floating windows
inline const QColor card       {0xFD, 0xFE, 0xFC};
inline const QColor cardEdge   {0xA3, 0xB6, 0x9F};
inline const QColor ink        {0x1E, 0x4B, 0x46};
inline const QColor inkText    {0xF1, 0xF7, 0xF0};
inline const QColor penRed     {0xC9, 0x45, 0x3B};
inline const QColor shadow     {0x14, 0x32, 0x2D, 0x5A};

// Scroll bars
inline const QColor track      {0xE1, 0xEA, 0xDE};
inline const QColor handle     {0xA9, 0xBB, 0xA5};
inline const QColor handleHot  {0x86, 0xA0, 0x82};

constexpr int    titleHeight = 30;
constexpr int    cardRadius  = 7;
constexpr double gridStep    = 24.0;   // one graph-paper square, in px at 100% zoom
constexpr int    gridMajorEvery = 5;   // heavier line every N squares

// Slim scroll bars. Set on the canvas scroll area; it cascades to the tables.
inline QString scrollBarStyle()
{
    return QString(
        "QScrollBar:vertical { background: %1; width: 12px; margin: 0; border: none; }"
        "QScrollBar:horizontal { background: %1; height: 12px; margin: 0; border: none; }"
        "QScrollBar::handle:vertical { background: %2; border-radius: 4px; min-height: 30px; margin: 2px; }"
        "QScrollBar::handle:horizontal { background: %2; border-radius: 4px; min-width: 30px; margin: 2px; }"
        "QScrollBar::handle:vertical:hover, QScrollBar::handle:horizontal:hover { background: %3; }"
        "QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; background: none; border: none; }"
        "QScrollBar::add-page, QScrollBar::sub-page { background: none; }"
        "QAbstractScrollArea::corner { background: %1; }"
    ).arg(track.name(), handle.name(), handleHot.name());
}

} // namespace LabTheme
