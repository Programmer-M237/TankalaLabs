#pragma once
#include <QWidget>

class QHBoxLayout;
class RibbonGroup;

class RibbonPage : public QWidget {
    Q_OBJECT
public:
    explicit RibbonPage(QWidget *parent = nullptr);
    RibbonGroup *addGroup(const QString &title);

private:
    QHBoxLayout *m_layout;
};
