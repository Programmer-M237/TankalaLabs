#pragma once
#include <QWidget>
#include <QHBoxLayout>

class RibbonGroup : public QWidget {
    Q_OBJECT
public:
    explicit RibbonGroup(const QString &title, QWidget *parent = nullptr);
    QHBoxLayout *contentLayout() const { return m_content; }

private:
    QHBoxLayout *m_content;
};
