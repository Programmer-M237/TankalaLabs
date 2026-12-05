#include "ribbongroup.h"

#include <QLabel>
#include <QVBoxLayout>

RibbonGroup::RibbonGroup(const QString &title, QWidget *parent) : QWidget(parent)
{
    setObjectName("ribbonGroup");
    auto *main = new QVBoxLayout(this);
    main->setContentsMargins(6, 2, 6, 2);
    main->setSpacing(3);

    m_content = new QHBoxLayout();
    m_content->setSpacing(2);
    m_content->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    main->addLayout(m_content, 1);

    auto *label = new QLabel(title, this);
    label->setObjectName("ribbonGroupTitle");
    label->setAlignment(Qt::AlignCenter);
    main->addWidget(label);
}
