#pragma once

#include <QDialog>

class QLineEdit;
class QStackedWidget;
class QTreeWidget;
class QWidget;

namespace Ui {
class CombinatorialStructureDialog;
}

class CombinatorialStructureDialog : public QDialog {
    Q_OBJECT
public:
    explicit CombinatorialStructureDialog(QWidget *parent = nullptr);
    ~CombinatorialStructureDialog() override;

private:
    QWidget *createPlaceholderPage();
    void addPage(const QString &title, QWidget *page, const QString &selectionId = {});
    void filterPages(const QString &query);
    void showSelectedPage();

    Ui::CombinatorialStructureDialog *ui;
    QLineEdit *m_search = nullptr;
    QTreeWidget *m_tree = nullptr;
    QStackedWidget *m_pages = nullptr;
};
