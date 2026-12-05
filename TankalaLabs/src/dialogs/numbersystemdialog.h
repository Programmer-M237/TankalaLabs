#pragma once
#include <QDialog>

class QLineEdit;
class QStackedWidget;
class QTreeWidget;

// "Create Number System" modal window.
// The left navigation has a fixed initial width; the stacked pages use remaining space.
class NumberSystemDialog : public QDialog {
    Q_OBJECT
public:
    explicit NumberSystemDialog(QWidget *parent = nullptr);

private:
    QWidget *createSidebar();
    QWidget *createPlaceholderPage();
    void addPage(const QString &title, QWidget *page);
    void filterPages(const QString &query);
    void showSelectedPage();

    QLineEdit *m_search;
    QTreeWidget *m_tree;
    QStackedWidget *m_pages; // index 0 = placeholder, then one per tree row
};
