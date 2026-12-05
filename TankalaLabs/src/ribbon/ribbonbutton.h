#pragma once
#include <QToolButton>

class RibbonButton : public QToolButton {
    Q_OBJECT
public:
    enum SizeMode { Large, Medium, Small };

    explicit RibbonButton(const QString &text, const QIcon &icon, QWidget *parent = nullptr);
    void setSizeMode(SizeMode mode);
};
