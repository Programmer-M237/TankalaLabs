#include "ribbonpage.h"
#include "ribbongroup.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QSizePolicy>

RibbonPage::RibbonPage(QWidget *parent) : QWidget(parent)
{
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(10, 4, 10, 4);
    m_layout->setSpacing(8);
    m_layout->setAlignment(Qt::AlignLeft);
}

RibbonGroup *RibbonPage::addGroup(const QString &title)
{
    auto *group = new RibbonGroup(title, this);
    m_layout->addWidget(group);

    auto *sep = new QFrame(this);
    sep->setObjectName("ribbonGroupSeparator");
    sep->setFixedWidth(1);
    sep->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    sep->setFrameShape(QFrame::NoFrame);
    m_layout->addWidget(sep);

    return group;
}
