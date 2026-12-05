// generatortablemodel.h
//
// The ONE model behind every table of the lab (floating window and tab alike).
// It stores nothing: each cell is asked from a TableGenerator when the view
// paints it, and the last few rows are kept in a small cache.
//
// Qt row numbers are an int, and QHeaderView also stores the total height in
// pixels as an int (rows x row height must stay under 2^31, or Qt crashes).
// A number system can have 10^3000 rows, so the table is cut into PAGES of
// kPageRows rows. Most objects fit in one page and you never notice. For bigger
// ones use setPage() / jumpTo() (the tab view has a page bar for this).
#pragma once

#include "maths.h"

#include <QAbstractTableModel>
#include <QHash>

#include <memory>

class GeneratorTableModel : public QAbstractTableModel {
    Q_OBJECT
public:
    static constexpr int kPageRows = 50000000;   // 50M rows x 30 px = 1.5e9 px < 2^31

    explicit GeneratorTableModel(std::shared_ptr<const TableGenerator> generator,
                                 QObject *parent = nullptr);

    // Swap the algorithm (e.g. the object was edited): the views refresh themselves.
    void setGenerator(std::shared_ptr<const TableGenerator> generator);
    std::shared_ptr<const TableGenerator> generator() const { return m_generator; }

    // ---- QAbstractTableModel ----
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

    // ---- paging / navigation ----
    BigUInt totalRows() const;
    BigUInt pageCount() const;
    BigUInt page() const { return m_page; }
    bool setPage(const BigUInt &page);              // false if there is no such page
    BigUInt globalIndex(int row) const;             // row of the current page -> real index
    int jumpTo(const BigUInt &index);               // switches page if needed; returns the row
                                                    // inside the page, or -1 if index is out of range
signals:
    void pageChanged();

private:
    void recomputeRows();
    const QStringList &cellsOfRow(int row) const;

    std::shared_ptr<const TableGenerator> m_generator;
    BigUInt m_page;                                 // current page, 0-based
    int m_rows = 0;                                 // rows in the current page
    mutable QHash<int, QStringList> m_cache;        // row of the page -> its cells
};
