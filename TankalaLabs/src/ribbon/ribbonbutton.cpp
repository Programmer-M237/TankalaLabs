#include "ribbonbutton.h"

RibbonButton::RibbonButton(const QString &text, const QIcon &icon, QWidget *parent)
    : QToolButton(parent)
{
    setText(text);
    setIcon(icon);
    setToolTip(text);
    setAutoRaise(true);
    setSizeMode(Large);
}

void RibbonButton::setSizeMode(SizeMode mode)
{
    // reset limits left by a previous mode
    setMinimumSize(0, 0);
    setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);

    if (mode == Large) {
        setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        setIconSize(QSize(32, 32));
        setMinimumWidth(56);
        setFixedHeight(72);
    } else if (mode == Medium) {
        setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        setIconSize(QSize(16, 16));
        setMinimumWidth(70);
        setFixedHeight(24);
    } else {
        setToolButtonStyle(Qt::ToolButtonIconOnly);
        setIconSize(QSize(16, 16));
        setFixedSize(24, 24);
    }
}
