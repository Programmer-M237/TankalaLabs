// maths.h
//
// The "on the fly" generators: they turn a row number into the cells of that
// row, without ever storing the table. Nothing in this file is a QObject, so
// there is NO Q_OBJECT here (that is what broke AutoMoc before).
//
//   BigUInt         unsigned whole number of any size (b^n is often > 2^64)
//   TableGenerator  the interface every object type implements to feed a table
//   NSGenerator     the generator of a Number System (NS)
//
#pragma once

#include <QList>
#include <QString>
#include <QStringList>

#include "tankalalanguage.h"

#include <vector>

// ============================================================================
//  BigUInt -- unsigned integer of unlimited size.
//  Limbs are base 1,000,000,000 (little endian), so printing in decimal is
//  cheap. Only the operations the lab needs are provided: multiply, add and
//  divide by a small number (<= 4,294,967,295), compare, print, parse.
// ============================================================================
class BigUInt {
public:
    BigUInt() = default;
    BigUInt(quint64 value);

    static BigUInt fromDecimal(const QString &text, bool *ok = nullptr);
    static BigUInt pow(quint32 base, quint32 exponent);       // base ^ exponent

    bool isZero() const { return m_limbs.empty(); }
    QString toString() const;                                 // decimal
    bool toU64(quint64 *out) const;                           // false if it does not fit

    void mulSmall(quint32 m);                                 // *= m
    void addSmall(quint32 a);                                 // += a
    bool subSmall(quint32 a);                                 // -= a; false (and unchanged) if the value is smaller than a
    quint32 divModSmall(quint32 d);                           // /= d, returns the remainder (d > 0)
    quint32 modSmall(quint32 d) const;                        // remainder only, value unchanged

    friend bool operator==(const BigUInt &a, const BigUInt &b) { return a.m_limbs == b.m_limbs; }
    friend bool operator!=(const BigUInt &a, const BigUInt &b) { return !(a == b); }
    friend bool operator<(const BigUInt &a, const BigUInt &b);
    friend bool operator<=(const BigUInt &a, const BigUInt &b) { return !(b < a); }
    friend bool operator>(const BigUInt &a, const BigUInt &b) { return b < a; }
    friend bool operator>=(const BigUInt &a, const BigUInt &b) { return !(a < b); }

private:
    static constexpr quint32 kBase = 1000000000u;
    void trim();
    std::vector<quint32> m_limbs;   // little endian, no zero limb at the top (zero = empty)
};

// ============================================================================
//  TableGenerator -- what a table needs from an object.
//  The model (GeneratorTableModel) only ever talks to this interface, so the
//  next object types (CS, FNS, EV, ...) plug in by implementing it.
//  Generators are immutable after construction: share them freely.
// ============================================================================
class TableGenerator {
public:
    virtual ~TableGenerator() = default;

    virtual const BigUInt &rowCount() const = 0;               // how many rows exist (unlimited size)
    virtual int columnCount() const = 0;
    virtual QString columnTitle(int column) const = 0;
    virtual bool alignRight(int /*column*/) const { return false; }

    // All cells of ONE row. index is in [0, rowCount()).
    virtual QStringList row(const BigUInt &index) const = 0;
};

// ============================================================================
//  NSGenerator -- number system with n digits, of which the last f are after
//  the point (f = 0: whole numbers only). Radix bases repeat from the right.
//
//  Columns: Index | one column per digit (and a dot column when f > 0).
//  Digit values are displayed using the symbol table; formulas still receive
//  integers. Radix lists shorter than n are repeated, aligned to the right.
// ============================================================================
class NSGenerator final : public TableGenerator {
public:
    // Out-of-range arguments are clamped (radices >= 1, n >= 1,
    // 0 <= f <= n-1), so the constructor never fails. Use isValid() first.
    NSGenerator(QList<int> radixBases, int numOfDigits, int numOfDigitsAfterPoint,
                QList<TankalaDynamicProperty> dynamicProperties = {});

    static bool isValid(const QList<int> &radixBases, int numOfDigits,
                        int numOfDigitsAfterPoint, QString *why = nullptr);
    static bool isValid(int base, int numOfDigits, int numOfDigitsAfterPoint,
                        QString *why = nullptr);
    static QList<int> expandRadices(const QList<int> &radixBases, int numOfDigits);

    const QList<int> &radixBases() const { return m_radixBases; }
    const QList<int> &digitBases() const { return m_digitBases; }
    const QStringList &digitProperties() const { return m_columnProperties; }
    int numOfDigits() const { return m_n; }
    int numOfDigitsAfterPoint() const { return m_f; }
    bool isFractional() const { return m_f > 0; }

    // ---- the algorithm itself ----
    // index -> digits, most significant first, always exactly n digits
    QList<quint32> digitsOf(const BigUInt &index) const;
    // digits (most significant first, n of them) -> index. ok = false if a digit
    // is outside its position's radix.
    BigUInt indexOf(const QList<quint32> &digits, bool *ok = nullptr) const;
    QString formatNumber(const QList<quint32> &digits) const;  // symbols joined, e.g. "101.01"
    QString exactValue(const QList<quint32> &digits) const;    // "5", "3/4", "5 3/4"

    // ---- TableGenerator ----
    const BigUInt &rowCount() const override { return m_total; }
    int columnCount() const override
    {
        return 1 + m_n + (m_f > 0 ? 1 : 0) + m_dynamicProperties.size();
    }
    QString columnTitle(int column) const override;
    bool alignRight(int column) const override;
    QStringList row(const BigUInt &index) const override;

private:
    BigUInt horner(const QList<quint32> &digits, int from, int to) const;

    QList<int> m_radixBases;
    QList<int> m_digitBases;
    int m_n;
    int m_f;
    QStringList m_columnProperties;
    QList<TankalaDynamicProperty> m_dynamicProperties;
    BigUInt m_total;                               // product of digit radices
    BigUInt m_denominator;                         // product of fractional digit radices
    QList<std::pair<quint32, int>> m_primes;       // prime factors of fractional radices
};
