#pragma once
#include <QWidget>

class QToolButton;
class QTreeWidget;
class QTreeWidgetItem;

// Content of the Entities dock: header, colour legend, entity list, create buttons.
class EntitiesPanel : public QWidget {
    Q_OBJECT
public:
    enum Type { NumberSystem, CombinatorialStructure, FunctionalObject };

    explicit EntitiesPanel(QWidget *parent = nullptr);

    QTreeWidgetItem *addEntity(Type type, const QString &name);

signals:
    // Connect these to your canvas / model later
    void entityAdded(QTreeWidgetItem *item);
    void entityVisibilityChanged(QTreeWidgetItem *item, bool visible);

private:
    void setEntityVisible(QTreeWidgetItem *item, bool visible);
    void toggleAll();                                   // header eye
    void showContextMenu(const QPoint &pos);            // rename / duplicate / delete

    QTreeWidget *m_list;
    QToolButton *m_allEye;
};
