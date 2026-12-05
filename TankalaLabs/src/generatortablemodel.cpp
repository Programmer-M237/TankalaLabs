// generatortablemodel.cpp
#include "generatortablemodel.h"

namespace {
constexpr int kMaxCachedRows = 600;   // a screen shows ~50 rows; this keeps scrolling smooth
}

GeneratorTableModel::GeneratorTableModel(std::shared_ptr<const TableGenerator> generator, QObject *parent)
    : QAbstractTableModel(parent), m_generator(std::move(generator))
{
    recomputeRows();
}

void GeneratorTableModel::setGenerator(std::shared_ptr<const TableGenerator> generator)
{
    beginResetModel();
    m_generator = std::move(generator);
    m_page = BigUInt();
    m_cache.clear();
    recomputeRows();
    endResetModel();
}

// ------------------------------------------------------------------- sizes
BigUInt GeneratorTableModel::totalRows() const
{
    return m_generator ? m_generator->rowCount() : BigUInt();
}

BigUInt GeneratorTableModel::pageCount() const
{
    BigUInt pages = totalRows();
    pages.addSmall(kPageRows - 1);      // ceil(total / kPageRows)
    pages.divModSmall(kPageRows);
    return pages;
}

void GeneratorTableModel::recomputeRows()
{
    const BigUInt total = totalRows();
    quint64 small = 0;
    if (total.toU64(&small) && small <= quint64(kPageRows)) {
        m_rows = int(small);            // everything fits in the single page
        return;
    }
    // More than one page: all pages are full except the last
    const quint32 tail = total.modSmall(kPageRows);
    BigUInt pageNumberPlusOne = m_page;
    pageNumberPlusOne.addSmall(1);
    m_rows = (pageNumberPlusOne == pageCount()) ? int(tail == 0 ? kPageRows : tail) : kPageRows;
}

bool GeneratorTableModel::setPage(const BigUInt &page)
{
    if (!(page < pageCount()))
        return false;
    if (page == m_page)
        return true;
    beginResetModel();
    m_page = page;
    m_cache.clear();
    recomputeRows();
    endResetModel();
    emit pageChanged();
    return true;
}

BigUInt GeneratorTableModel::globalIndex(int row) const
{
    BigUInt index = m_page;
    index.mulSmall(kPageRows);
    index.addSmall(quint32(row));
    return index;
}

int GeneratorTableModel::jumpTo(const BigUInt &index)
{
    if (!(index < totalRows()))
        return -1;
    BigUInt page = index;
    const quint32 row = page.divModSmall(kPageRows);
    if (!setPage(page))
        return -1;
    return int(row);
}

// ----------------------------------------------------------------- the model
int GeneratorTableModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_rows;
}

int GeneratorTableModel::columnCount(const QModelIndex &parent) const
{
    return (parent.isValid() || !m_generator) ? 0 : m_generator->columnCount();
}

const QStringList &GeneratorTableModel::cellsOfRow(int row) const
{
    auto it = m_cache.constFind(row);
    if (it != m_cache.constEnd())
        return *it;
    if (m_cache.size() >= kMaxCachedRows)
        m_cache.clear();
    return *m_cache.insert(row, m_generator->row(globalIndex(row)));
}

QVariant GeneratorTableModel::data(const QModelIndex &index, int role) const
{
    if (!m_generator || !index.isValid() || index.row() >= m_rows || index.column() >= m_generator->columnCount())
        return {};

    switch (role) {
    case Qt::DisplayRole:
    case Qt::ToolTipRole:               // long numbers are elided in the cell; the tooltip shows all
    case Qt::EditRole:
        return cellsOfRow(index.row()).value(index.column());
    case Qt::TextAlignmentRole:
        return int(Qt::AlignHCenter | Qt::AlignVCenter);
    default:
        return {};
    }
}

QVariant GeneratorTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (!m_generator)
        return {};
    if (role == Qt::TextAlignmentRole)
        return int(Qt::AlignHCenter | Qt::AlignVCenter);
    if (orientation == Qt::Horizontal) {
        const QString title = m_generator->columnTitle(section);
        return role == Qt::DisplayRole ? QVariant(title) : QVariant();
    }
    return role == Qt::DisplayRole ? QVariant(globalIndex(section).toString()) : QVariant();
}

Qt::ItemFlags GeneratorTableModel::flags(const QModelIndex &index) const
{
    return index.isValid() ? (Qt::ItemIsEnabled | Qt::ItemIsSelectable) : Qt::NoItemFlags;
}
