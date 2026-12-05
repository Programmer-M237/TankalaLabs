// maths.cpp
#include "maths.h"
#include "symbols.h"

#include <QtGlobal>

#include <limits>
#include <utility>

namespace {

QString symbolForValue(qlonglong value)
{
    if (value >= 0 && value <= std::numeric_limits<int>::max()) {
        const std::optional<QString> mapped = get_symbol(static_cast<int>(value));
        if (mapped)
            return *mapped;
    }
    return QString::number(value);
}

} // namespace

// ============================================================================
//  BigUInt
// ============================================================================
BigUInt::BigUInt(quint64 value)
{
    while (value) {
        m_limbs.push_back(quint32(value % kBase));
        value /= kBase;
    }
}

void BigUInt::trim()
{
    while (!m_limbs.empty() && m_limbs.back() == 0)
        m_limbs.pop_back();
}

BigUInt BigUInt::pow(quint32 base, quint32 exponent)
{
    BigUInt r(1);
    for (quint32 i = 0; i < exponent; ++i)
        r.mulSmall(base);
    return r;
}

BigUInt BigUInt::fromDecimal(const QString &text, bool *ok)
{
    const QString s = text.trimmed();
    BigUInt r;
    bool good = !s.isEmpty();
    for (const QChar c : s) {
        if (c < QLatin1Char('0') || c > QLatin1Char('9')) { good = false; break; }
        r.mulSmall(10);
        r.addSmall(quint32(c.unicode() - '0'));
    }
    if (ok) *ok = good;
    return good ? r : BigUInt();
}

QString BigUInt::toString() const
{
    if (m_limbs.empty())
        return QStringLiteral("0");
    QString s;
    s.reserve(int(m_limbs.size()) * 9);
    s += QString::number(m_limbs.back());
    for (int i = int(m_limbs.size()) - 2; i >= 0; --i)
        s += QString::number(m_limbs[size_t(i)]).rightJustified(9, QLatin1Char('0'));
    return s;
}

bool BigUInt::toU64(quint64 *out) const
{
    quint64 v = 0;
    for (int i = int(m_limbs.size()) - 1; i >= 0; --i) {
        const quint64 limb = m_limbs[size_t(i)];
        if (v > (std::numeric_limits<quint64>::max() - limb) / kBase)
            return false;
        v = v * kBase + limb;
    }
    if (out) *out = v;
    return true;
}

void BigUInt::mulSmall(quint32 m)
{
    if (m == 0 || m_limbs.empty()) { m_limbs.clear(); return; }
    quint64 carry = 0;
    for (quint32 &limb : m_limbs) {
        const quint64 cur = quint64(limb) * m + carry;   // < 1e9 * 4.3e9 + 4.3e9: fits
        limb = quint32(cur % kBase);
        carry = cur / kBase;
    }
    while (carry) {
        m_limbs.push_back(quint32(carry % kBase));
        carry /= kBase;
    }
}

void BigUInt::addSmall(quint32 a)
{
    quint64 carry = a;
    for (size_t i = 0; carry; ++i) {
        if (i == m_limbs.size())
            m_limbs.push_back(0);
        const quint64 cur = quint64(m_limbs[i]) + carry;
        m_limbs[i] = quint32(cur % kBase);
        carry = cur / kBase;
    }
}

bool BigUInt::subSmall(quint32 a)
{
    if (*this < BigUInt(a))
        return false;
    quint64 borrow = a;
    for (size_t i = 0; borrow && i < m_limbs.size(); ++i) {
        const quint64 take = borrow % kBase;
        borrow /= kBase;
        quint64 limb = m_limbs[i];
        if (limb >= take) {
            limb -= take;
        } else {
            limb = limb + kBase - take;
            ++borrow;                       // borrow one from the next limb
        }
        m_limbs[i] = quint32(limb);
    }
    trim();
    return true;
}

quint32 BigUInt::divModSmall(quint32 d)
{
    Q_ASSERT(d > 0);
    quint64 rem = 0;
    for (int i = int(m_limbs.size()) - 1; i >= 0; --i) {
        const quint64 cur = rem * kBase + m_limbs[size_t(i)];   // rem < d <= 4.3e9: fits
        m_limbs[size_t(i)] = quint32(cur / d);
        rem = cur % d;
    }
    trim();
    return quint32(rem);
}

quint32 BigUInt::modSmall(quint32 d) const
{
    Q_ASSERT(d > 0);
    quint64 rem = 0;
    for (int i = int(m_limbs.size()) - 1; i >= 0; --i)
        rem = (rem * kBase + m_limbs[size_t(i)]) % d;
    return quint32(rem);
}

bool operator<(const BigUInt &a, const BigUInt &b)
{
    if (a.m_limbs.size() != b.m_limbs.size())
        return a.m_limbs.size() < b.m_limbs.size();
    for (int i = int(a.m_limbs.size()) - 1; i >= 0; --i) {
        if (a.m_limbs[size_t(i)] != b.m_limbs[size_t(i)])
            return a.m_limbs[size_t(i)] < b.m_limbs[size_t(i)];
    }
    return false;
}

// ============================================================================
//  NSGenerator
// ============================================================================
bool NSGenerator::isValid(const QList<int> &radixBases, int numOfDigits,
                          int numOfDigitsAfterPoint, QString *why)
{
    auto fail = [why](const QString &text) { if (why) *why = text; return false; };
    if (radixBases.isEmpty())
        return fail(QStringLiteral("At least one radix base is required."));
    for (int base : radixBases) {
        if (base < 1)
            return fail(QStringLiteral("Every radix base must be at least 1."));
    }
    if (numOfDigits < 1)
        return fail(QStringLiteral("A number system needs at least 1 digit."));
    if (numOfDigitsAfterPoint < 0)
        return fail(QStringLiteral("The number of digits after the point cannot be negative."));
    if (numOfDigitsAfterPoint > 0 && numOfDigitsAfterPoint >= numOfDigits)
        return fail(QStringLiteral("At least one digit must stay before the point."));
    return true;
}

bool NSGenerator::isValid(int base, int numOfDigits, int numOfDigitsAfterPoint, QString *why)
{
    return isValid(QList<int>{base}, numOfDigits, numOfDigitsAfterPoint, why);
}

QList<int> NSGenerator::expandRadices(const QList<int> &radixBases, int numOfDigits)
{
    if (numOfDigits <= 0)
        return {};

    QList<int> bases = radixBases;
    if (bases.isEmpty())
        bases.append(1);

    const int first = (bases.size() - (numOfDigits % bases.size())) % bases.size();
    QList<int> expanded;
    expanded.reserve(numOfDigits);
    for (int i = 0; i < numOfDigits; ++i)
        expanded.append(bases.at((first + i) % bases.size()));
    return expanded;
}

NSGenerator::NSGenerator(QList<int> radixBases, int numOfDigits, int numOfDigitsAfterPoint,
                         QList<TankalaDynamicProperty> dynamicProperties)
    : m_radixBases(std::move(radixBases))
    , m_n(qMax(1, numOfDigits))
    , m_f(qBound(0, numOfDigitsAfterPoint, qMax(1, numOfDigits) - 1))
    , m_dynamicProperties(std::move(dynamicProperties))
{
    if (m_radixBases.isEmpty())
        m_radixBases.append(1);
    for (int &base : m_radixBases)
        base = qMax(1, base);
    m_digitBases = expandRadices(m_radixBases, m_n);

    m_total = BigUInt(1);
    for (int base : m_digitBases)
        m_total.mulSmall(quint32(base));

    const int wholeDigits = m_n - m_f;
    m_denominator = BigUInt(1);
    for (int i = wholeDigits; i < m_n; ++i) {
        quint32 rest = quint32(m_digitBases[i]);
        m_denominator.mulSmall(rest);
        for (quint32 p = 2; quint64(p) * p <= rest; ++p) {
            int exponent = 0;
            while (rest % p == 0) {
                rest /= p;
                ++exponent;
            }
            if (exponent)
                m_primes.append({p, exponent});
        }
        if (rest > 1)
            m_primes.append({rest, 1});
    }

    m_columnProperties.reserve(m_n);
    for (int base : m_digitBases)
        m_columnProperties.append(QStringLiteral("Base %1 Number System").arg(base));
}

QString NSGenerator::columnTitle(int column) const
{
    if (column == 0)
        return QStringLiteral("Index");
    if (column < 0 || column >= columnCount())
        return {};

    const int staticColumnCount = m_n + (m_f > 0 ? 1 : 0);
    if (column > staticColumnCount)
        return m_dynamicProperties.value(column - staticColumnCount - 1).name;

    int digitColumn = column - 1;
    if (m_f > 0) {
        const int pointColumn = m_n - m_f;
        if (digitColumn == pointColumn)
            return QStringLiteral("dot");
        if (digitColumn > pointColumn)
            --digitColumn;
    }
    return m_columnProperties.value(digitColumn);
}

bool NSGenerator::alignRight(int column) const
{
    if (column == 0)
        return true;
    if (column < 1 || column >= columnCount())
        return false;
    return !(m_f > 0 && column - 1 == m_n - m_f);
}

QList<quint32> NSGenerator::digitsOf(const BigUInt &index) const
{
    QList<quint32> digits(m_n, 0);
    BigUInt x = index;
    for (int k = m_n - 1; k >= 0 && !x.isZero(); --k)       // least significant digit first
        digits[k] = x.divModSmall(quint32(m_digitBases[k]));
    return digits;
}

BigUInt NSGenerator::horner(const QList<quint32> &digits, int from, int to) const
{
    BigUInt r;
    for (int i = from; i < to; ++i) {
        r.mulSmall(quint32(m_digitBases[i]));
        r.addSmall(digits[i]);
    }
    return r;
}

BigUInt NSGenerator::indexOf(const QList<quint32> &digits, bool *ok) const
{
    bool good = (digits.size() == m_n);
    if (good) {
        for (int i = 0; i < digits.size(); ++i) {
            if (digits[i] >= quint32(m_digitBases[i])) {
                good = false;
                break;
            }
        }
    }
    if (ok) *ok = good;
    return good ? horner(digits, 0, m_n) : BigUInt();
}

QString NSGenerator::formatNumber(const QList<quint32> &digits) const
{
    const int whole = m_n - m_f;
    QString formatted;
    for (int i = 0; i < m_n; ++i) {
        if (i == whole)
            formatted += QLatin1Char('.');
        formatted += symbolForValue(qlonglong(digits[i]));
    }
    return formatted;
}

QString NSGenerator::exactValue(const QList<quint32> &digits) const
{
    const int whole = m_n - m_f;
    const BigUInt w = horner(digits, 0, whole);
    if (m_f == 0)
        return w.toString();

    BigUInt num = horner(digits, whole, m_n);     // numerator over the fractional radix product
    if (num.isZero())
        return w.toString();

    // The fractional denominator is a product of the fractional radices.
    // Its prime factors are collected per position for exact simplification.
    BigUInt den = m_denominator;
    for (const auto &[p, e] : m_primes) {
        const int cap = e * m_f;
        for (int v = 0; v < cap && num.modSmall(p) == 0; ++v) {
            num.divModSmall(p);
            den.divModSmall(p);
        }
    }

    const QString fraction = num.toString() + QLatin1Char('/') + den.toString();
    return w.isZero() ? fraction : w.toString() + QLatin1Char(' ') + fraction;
}

QStringList NSGenerator::row(const BigUInt &index) const
{
    const QList<quint32> digits = digitsOf(index);
    QStringList cells;
    cells << index.toString();
    const int wholeDigits = m_n - m_f;
    for (int i = 0; i < m_n; ++i) {
        if (m_f > 0 && i == wholeDigits)
            cells << QStringLiteral(".");
        cells << symbolForValue(qlonglong(digits[i]));
    }

    TankalaEnvironment environment;
    for (int i = 0; i < digits.size(); ++i) {
        const qlonglong digit = qlonglong(digits[i]);
        const QString number = QString::number(i + 1);
        environment.setInteger(QStringLiteral("C%1").arg(number), digit);
        environment.setInteger(QStringLiteral("C_%1").arg(number), digit);
        environment.setInteger(QStringLiteral("Digit_%1").arg(number), digit);
        environment.setInteger(QStringLiteral("Digit %1").arg(number), digit);
    }
    for (const TankalaDynamicProperty &property : m_dynamicProperties) {
        const TankalaResult result = TankalaLanguage::evaluate(property.formula, environment);
        if (!result.ok) {
            cells << QStringLiteral("#ERROR: %1").arg(result.error);
            continue;
        }

        const int type = result.value.userType();
        const bool typeMatches =
            property.outputType == TankalaOutputType::Any ||
            (property.outputType == TankalaOutputType::Integer &&
             (type == QMetaType::Int || type == QMetaType::LongLong)) ||
            (property.outputType == TankalaOutputType::String && type == QMetaType::QString) ||
            (property.outputType == TankalaOutputType::Boolean && type == QMetaType::Bool);
        if (!typeMatches) {
            cells << QStringLiteral("#TYPE ERROR: expected %1")
                         .arg(tankalaOutputTypeName(property.outputType));
            continue;
        }
        if (type == QMetaType::Bool) {
            cells << (result.value.toBool() ? QStringLiteral("true") : QStringLiteral("false"));
        } else if (type == QMetaType::Int || type == QMetaType::LongLong) {
            cells << symbolForValue(result.value.toLongLong());
        } else {
            cells << result.value.toString();
        }
    }
    return cells;
}
