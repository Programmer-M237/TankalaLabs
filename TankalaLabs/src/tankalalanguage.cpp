#include "tankalalanguage.h"

#include <QChar>
#include <QLocale>

#include <cmath>
#include <limits>

namespace {

QString normalizeName(const QString &name)
{
    QString out;
    for (QChar c : name) {
        if (c.isLetterOrNumber())
            out += c.toLower();
        else
            out += QLatin1Char('_');
    }
    return out;
}

enum class TokenType {
    End,
    Number,
    String,
    Identifier,
    Plus, Minus, Star, Slash, Percent,
    EqualEqual, NotEqual, Less, LessEqual, Greater, GreaterEqual,
    AndAnd, OrOr, Bang, Question, Colon,
    LeftParen, RightParen, Comma
};

struct Token {
    TokenType type = TokenType::End;
    QString text;
    qlonglong number = 0;
};

class Lexer {
public:
    explicit Lexer(const QString &text) : m_text(text) {}

    QList<Token> all();

private:
    Token next();
    void skipSpace();

    QString m_text;
    int m_pos = 0;
};

void Lexer::skipSpace()
{
    while (m_pos < m_text.size() && m_text[m_pos].isSpace())
        ++m_pos;
}

Token Lexer::next()
{
    skipSpace();
    if (m_pos >= m_text.size())
        return {TokenType::End, QString(), 0};

    const QChar c = m_text[m_pos++];
    if (c.isDigit()) {
        int start = m_pos - 1;
        qlonglong number = c.digitValue();
        while (m_pos < m_text.size() && m_text[m_pos].isDigit()) {
            const int digit = m_text[m_pos++].digitValue();
            if (number > (std::numeric_limits<qlonglong>::max() - digit) / 10) {
                return {TokenType::End, QStringLiteral("Number is too large"), 0};
            }
            number = number * 10 + digit;
        }
        return {TokenType::Number, m_text.mid(start, m_pos - start), number};
    }
    if (c == QLatin1Char('\"') || c == QLatin1Char('\'')) {
        const QChar quote = c;
        QString value;
        while (m_pos < m_text.size()) {
            const QChar ch = m_text[m_pos++];
            if (ch == quote)
                return {TokenType::String, value, 0};
            if (ch == QLatin1Char('\\') && m_pos < m_text.size()) {
                const QChar escaped = m_text[m_pos++];
                if (escaped == QLatin1Char('n')) value += QLatin1Char('\n');
                else if (escaped == QLatin1Char('t')) value += QLatin1Char('\t');
                else value += escaped;
            } else {
                value += ch;
            }
        }
        return {TokenType::End, QStringLiteral("Unterminated string"), 0};
    }
    if (c.isLetter() || c == QLatin1Char('_')) {
        int start = m_pos - 1;
        while (m_pos < m_text.size()) {
            const QChar ch = m_text[m_pos];
            if (!(ch.isLetterOrNumber() || ch == QLatin1Char('_')))
                break;
            ++m_pos;
        }
        const QString word = m_text.mid(start, m_pos - start);
        return {TokenType::Identifier, word, 0};
    }

    auto two = [this](QChar second) {
        return m_pos < m_text.size() && m_text[m_pos] == second;
    };
    switch (c.toLatin1()) {
    case '+': return {TokenType::Plus, QStringLiteral("+"), 0};
    case '-': return {TokenType::Minus, QStringLiteral("-"), 0};
    case '*': return {TokenType::Star, QStringLiteral("*"), 0};
    case '/': return {TokenType::Slash, QStringLiteral("/"), 0};
    case '%': return {TokenType::Percent, QStringLiteral("%"), 0};
    case '=':
        if (two(QLatin1Char('='))) { ++m_pos; return {TokenType::EqualEqual, QStringLiteral("=="), 0}; }
        return {TokenType::End, QStringLiteral("Use == for equality"), 0};
    case '!':
        if (two(QLatin1Char('='))) { ++m_pos; return {TokenType::NotEqual, QStringLiteral("!="), 0}; }
        return {TokenType::Bang, QStringLiteral("!"), 0};
    case '<':
        if (two(QLatin1Char('='))) { ++m_pos; return {TokenType::LessEqual, QStringLiteral("<="), 0}; }
        return {TokenType::Less, QStringLiteral("<"), 0};
    case '>':
        if (two(QLatin1Char('='))) { ++m_pos; return {TokenType::GreaterEqual, QStringLiteral(">="), 0}; }
        return {TokenType::Greater, QStringLiteral(">"), 0};
    case '&':
        if (two(QLatin1Char('&'))) { ++m_pos; return {TokenType::AndAnd, QStringLiteral("&&"), 0}; }
        break;
    case '|':
        if (two(QLatin1Char('|'))) { ++m_pos; return {TokenType::OrOr, QStringLiteral("||"), 0}; }
        break;
    case '?': return {TokenType::Question, QStringLiteral("?"), 0};
    case ':': return {TokenType::Colon, QStringLiteral(":"), 0};
    case '(': return {TokenType::LeftParen, QStringLiteral("("), 0};
    case ')': return {TokenType::RightParen, QStringLiteral(")"), 0};
    case ',': return {TokenType::Comma, QStringLiteral(","), 0};
    }
    return {TokenType::End, QStringLiteral("Unexpected character: ") + c, 0};
}

QList<Token> Lexer::all()
{
    QList<Token> tokens;
    for (;;) {
        Token token = next();
        if (token.type == TokenType::End) {
            if (!token.text.isEmpty())
                tokens.append(token);
            break;
        }
        tokens.append(token);
    }
    tokens.append({TokenType::End, QString(), 0});
    return tokens;
}

bool valueBoolean(const QVariant &value)
{
    if (value.userType() == QMetaType::Bool)
        return value.toBool();
    if (value.userType() == QMetaType::LongLong ||
        value.userType() == QMetaType::Int)
        return value.toLongLong() != 0;
    return !value.toString().isEmpty();
}

qlonglong valueInteger(const QVariant &value, bool *ok)
{
    if (value.userType() == QMetaType::LongLong ||
        value.userType() == QMetaType::Int)
        return value.toLongLong(ok);
    if (value.userType() == QMetaType::Bool)
        return value.toBool() ? 1 : 0;
    bool conversionOk = false;
    qlonglong integer = value.toLongLong(&conversionOk);
    if (ok) *ok = conversionOk;
    return integer;
}

bool valuesEqual(const QVariant &a, const QVariant &b)
{
    if (a.userType() == b.userType())
        return a == b;
    bool aOk = false, bOk = false;
    qlonglong ai = valueInteger(a, &aOk);
    qlonglong bi = valueInteger(b, &bOk);
    return aOk && bOk ? ai == bi : a.toString() == b.toString();
}

class Parser {
public:
    Parser(const QList<Token> &tokens, const TankalaEnvironment &environment)
        : m_tokens(tokens), m_environment(environment) {}

    TankalaResult parse();

private:
    const Token &peek() const { return m_tokens[m_pos]; }
    const Token &previous() const { return m_tokens[m_pos - 1]; }
    bool match(TokenType type);
    bool check(TokenType type) const;
    TankalaResult consume(TokenType type, const QString &message);

    TankalaResult expression();
    TankalaResult ternary();
    TankalaResult logicOr();
    TankalaResult logicAnd();
    TankalaResult equality();
    TankalaResult comparison();
    TankalaResult term();
    TankalaResult factor();
    TankalaResult unary();
    TankalaResult primary();
    TankalaResult call(const QString &name);
    static TankalaResult suppressedValue()
    {
        return {true, QString(), QVariant(qlonglong(0))};
    }

    QList<Token> m_tokens;
    const TankalaEnvironment &m_environment;
    int m_pos = 0;
    bool m_suppressEvaluation = false;
};

bool Parser::match(TokenType type)
{
    if (check(type)) { ++m_pos; return true; }
    return false;
}

bool Parser::check(TokenType type) const
{
    return peek().type == type;
}

TankalaResult Parser::consume(TokenType type, const QString &message)
{
    if (check(type))
        return {true, QString(), QVariant(previous().text)};
    return {false, message, {}};
}

TankalaResult Parser::parse()
{
    if (peek().type == TokenType::End)
        return {false, QStringLiteral("Formula is empty"), {}};
    TankalaResult result = expression();
    if (!result.ok)
        return result;
    if (peek().type != TokenType::End)
        return {false, QStringLiteral("Unexpected text: ") + peek().text, {}};
    return result;
}

TankalaResult Parser::expression()
{
    if (peek().type == TokenType::Identifier &&
        peek().text.compare(QLatin1String("if"), Qt::CaseInsensitive) == 0) {
        ++m_pos;
        TankalaResult condition = expression();
        if (!condition.ok)
            return condition;
        const bool enclosingSuppress = m_suppressEvaluation;
        const bool takeTrueBranch = !enclosingSuppress && valueBoolean(condition.value);
        if (!(peek().type == TokenType::Identifier &&
              peek().text.compare(QLatin1String("then"), Qt::CaseInsensitive) == 0))
            return {false, QStringLiteral("Expected 'then'"), {}};
        ++m_pos;
        m_suppressEvaluation = enclosingSuppress || !takeTrueBranch;
        TankalaResult whenTrue = expression();
        m_suppressEvaluation = enclosingSuppress;
        if (!whenTrue.ok)
            return whenTrue;
        if (!(peek().type == TokenType::Identifier &&
              peek().text.compare(QLatin1String("else"), Qt::CaseInsensitive) == 0))
            return {false, QStringLiteral("Expected 'else'"), {}};
        ++m_pos;
        m_suppressEvaluation = enclosingSuppress || takeTrueBranch;
        TankalaResult whenFalse = expression();
        m_suppressEvaluation = enclosingSuppress;
        if (!whenFalse.ok)
            return whenFalse;
        if (enclosingSuppress)
            return suppressedValue();
        return takeTrueBranch ? whenTrue : whenFalse;
    }
    return ternary();
}

TankalaResult Parser::ternary()
{
    TankalaResult condition = logicOr();
    if (!condition.ok)
        return condition;
    if (match(TokenType::Question)) {
        const bool enclosingSuppress = m_suppressEvaluation;
        const bool takeTrueBranch = !enclosingSuppress && valueBoolean(condition.value);
        m_suppressEvaluation = enclosingSuppress || !takeTrueBranch;
        TankalaResult whenTrue = expression();
        m_suppressEvaluation = enclosingSuppress;
        if (!whenTrue.ok)
            return whenTrue;
        if (!match(TokenType::Colon))
            return {false, QStringLiteral("Expected ':' in ternary expression"), {}};
        m_suppressEvaluation = enclosingSuppress || takeTrueBranch;
        TankalaResult whenFalse = ternary();
        m_suppressEvaluation = enclosingSuppress;
        if (!whenFalse.ok)
            return whenFalse;
        if (enclosingSuppress)
            return suppressedValue();
        return takeTrueBranch ? whenTrue : whenFalse;
    }
    return condition;
}

TankalaResult Parser::logicOr()
{
    TankalaResult left = logicAnd();
    if (!left.ok) return left;
    while (match(TokenType::OrOr)) {
        const bool enclosingSuppress = m_suppressEvaluation;
        const bool evaluateRight = !enclosingSuppress && !valueBoolean(left.value);
        m_suppressEvaluation = enclosingSuppress || !evaluateRight;
        TankalaResult right = logicAnd();
        m_suppressEvaluation = enclosingSuppress;
        if (!right.ok) return right;
        left = enclosingSuppress
                   ? suppressedValue()
                   : TankalaResult{true, QString(),
                                   QVariant(valueBoolean(left.value) || valueBoolean(right.value))};
    }
    return left;
}

TankalaResult Parser::logicAnd()
{
    TankalaResult left = equality();
    if (!left.ok) return left;
    while (match(TokenType::AndAnd)) {
        const bool enclosingSuppress = m_suppressEvaluation;
        const bool evaluateRight = !enclosingSuppress && valueBoolean(left.value);
        m_suppressEvaluation = enclosingSuppress || !evaluateRight;
        TankalaResult right = equality();
        m_suppressEvaluation = enclosingSuppress;
        if (!right.ok) return right;
        left = enclosingSuppress
                   ? suppressedValue()
                   : TankalaResult{true, QString(),
                                   QVariant(valueBoolean(left.value) && valueBoolean(right.value))};
    }
    return left;
}

TankalaResult Parser::equality()
{
    TankalaResult left = comparison();
    if (!left.ok) return left;
    while (match(TokenType::EqualEqual) || match(TokenType::NotEqual)) {
        TokenType op = previous().type;
        TankalaResult right = comparison();
        if (!right.ok) return right;
        if (m_suppressEvaluation) {
            left = suppressedValue();
            continue;
        }
        bool equal = valuesEqual(left.value, right.value);
        left = {true, QString(), QVariant(op == TokenType::EqualEqual ? equal : !equal)};
    }
    return left;
}

TankalaResult Parser::comparison()
{
    TankalaResult left = term();
    if (!left.ok) return left;
    while (peek().type == TokenType::Less || peek().type == TokenType::LessEqual ||
           peek().type == TokenType::Greater || peek().type == TokenType::GreaterEqual) {
        TokenType op = peek().type;
        ++m_pos;
        TankalaResult right = term();
        if (!right.ok) return right;
        if (m_suppressEvaluation) {
            left = suppressedValue();
            continue;
        }
        bool aOk = false, bOk = false;
        qlonglong ai = valueInteger(left.value, &aOk);
        qlonglong bi = valueInteger(right.value, &bOk);
        bool result = false;
        if (aOk && bOk) {
            if (op == TokenType::Less) result = ai < bi;
            else if (op == TokenType::LessEqual) result = ai <= bi;
            else if (op == TokenType::Greater) result = ai > bi;
            else result = ai >= bi;
        } else {
            QString astr = left.value.toString();
            QString bstr = right.value.toString();
            if (op == TokenType::Less) result = astr < bstr;
            else if (op == TokenType::LessEqual) result = astr <= bstr;
            else if (op == TokenType::Greater) result = astr > bstr;
            else result = astr >= bstr;
        }
        left = {true, QString(), QVariant(result)};
    }
    return left;
}

TankalaResult Parser::term()
{
    TankalaResult left = factor();
    if (!left.ok) return left;
    while (match(TokenType::Plus) || match(TokenType::Minus)) {
        TokenType op = previous().type;
        TankalaResult right = factor();
        if (!right.ok) return right;
        if (m_suppressEvaluation) {
            left = suppressedValue();
            continue;
        }
        if (op == TokenType::Plus &&
            (left.value.userType() == QMetaType::QString ||
             right.value.userType() == QMetaType::QString)) {
            left = {true, QString(), QVariant(left.value.toString() + right.value.toString())};
        } else {
            bool aOk = false, bOk = false;
            qlonglong ai = valueInteger(left.value, &aOk);
            qlonglong bi = valueInteger(right.value, &bOk);
            if (!aOk || !bOk)
                return {false, QStringLiteral("Arithmetic operands must be integers"), {}};
            left = {true, QString(), QVariant(op == TokenType::Plus ? ai + bi : ai - bi)};
        }
    }
    return left;
}

TankalaResult Parser::factor()
{
    TankalaResult left = unary();
    if (!left.ok) return left;
    while (peek().type == TokenType::Star || peek().type == TokenType::Slash ||
           peek().type == TokenType::Percent) {
        TokenType op = peek().type;
        ++m_pos;
        TankalaResult right = unary();
        if (!right.ok) return right;
        if (m_suppressEvaluation) {
            left = suppressedValue();
            continue;
        }
        bool aOk = false, bOk = false;
        qlonglong ai = valueInteger(left.value, &aOk);
        qlonglong bi = valueInteger(right.value, &bOk);
        if (!aOk || !bOk)
            return {false, QStringLiteral("Arithmetic operands must be integers"), {}};
        if ((op == TokenType::Slash || op == TokenType::Percent) && bi == 0)
            return {false, QStringLiteral("Division by zero"), {}};
        qlonglong result = op == TokenType::Star ? ai * bi :
                           op == TokenType::Slash ? ai / bi : ai % bi;
        left = {true, QString(), QVariant(result)};
    }
    return left;
}

TankalaResult Parser::unary()
{
    if (match(TokenType::Bang)) {
        TankalaResult right = unary();
        if (!right.ok) return right;
        if (m_suppressEvaluation)
            return suppressedValue();
        return {true, QString(), QVariant(!valueBoolean(right.value))};
    }
    if (match(TokenType::Minus)) {
        TankalaResult right = unary();
        if (!right.ok) return right;
        if (m_suppressEvaluation)
            return suppressedValue();
        bool ok = false;
        qlonglong value = valueInteger(right.value, &ok);
        return ok ? TankalaResult{true, QString(), QVariant(-value)}
                  : TankalaResult{false, QStringLiteral("Unary minus requires an integer"), {}};
    }
    return primary();
}

TankalaResult Parser::primary()
{
    if (match(TokenType::Number))
        return {true, QString(), QVariant(previous().number)};
    if (match(TokenType::String))
        return {true, QString(), QVariant(previous().text)};
    if (match(TokenType::Identifier)) {
        const QString name = previous().text;
        const QString lower = name.toLower();
        if (lower == QLatin1String("true"))
            return {true, QString(), QVariant(true)};
        if (lower == QLatin1String("false"))
            return {true, QString(), QVariant(false)};
        if (check(TokenType::LeftParen))
            return call(name);
        QVariant variable = m_environment.value(name);
        if (!variable.isValid()) {
            for (const QString &candidate : m_environment.variables()) {
                if (normalizeName(candidate) == normalizeName(name))
                    return {true, QString(), m_environment.value(candidate)};
            }
            return {false, QStringLiteral("Unknown property or value: ") + name, {}};
        }
        if (m_suppressEvaluation)
            return suppressedValue();
        return {true, QString(), variable};
    }
    if (match(TokenType::LeftParen)) {
        TankalaResult inner = expression();
        if (!inner.ok) return inner;
        if (!match(TokenType::RightParen))
            return {false, QStringLiteral("Expected ')'"), {}};
        if (m_suppressEvaluation)
            return suppressedValue();
        return inner;
    }
    return {false, QStringLiteral("Expected a value"), {}};
}

TankalaResult Parser::call(const QString &name)
{
    ++m_pos; // (
    QList<QVariant> args;
    if (!check(TokenType::RightParen)) {
        for (;;) {
            TankalaResult arg = expression();
            if (!arg.ok) return arg;
            args.append(arg.value);
            if (!match(TokenType::Comma))
                break;
        }
    }
    if (!match(TokenType::RightParen))
        return {false, QStringLiteral("Expected ')' after function arguments"), {}};

    const QString lower = name.toLower();
    if (m_suppressEvaluation) {
        static const QStringList knownFunctions = {
            QStringLiteral("str"), QStringLiteral("string"), QStringLiteral("int"),
            QStringLiteral("abs"), QStringLiteral("min"), QStringLiteral("max"),
            QStringLiteral("len"), QStringLiteral("length"), QStringLiteral("lower"),
            QStringLiteral("lowercase"), QStringLiteral("upper"), QStringLiteral("uppercase"),
            QStringLiteral("trim"), QStringLiteral("substring"), QStringLiteral("substr"),
            QStringLiteral("replace"), QStringLiteral("contains"), QStringLiteral("startswith"),
            QStringLiteral("endswith"), QStringLiteral("is_em"), QStringLiteral("is_empty"),
            QStringLiteral("isempty")
        };
        if (!knownFunctions.contains(lower))
            return {false, QStringLiteral("Unknown function: ") + name, {}};
        return suppressedValue();
    }
    if (lower == QLatin1String("str") || lower == QLatin1String("string")) {
        if (args.size() != 1)
            return {false, QStringLiteral("str() requires one argument"), {}};
        return {true, QString(), QVariant(args[0].toString())};
    }
    if (lower == QLatin1String("int")) {
        if (args.size() != 1)
            return {false, QStringLiteral("int() requires one argument"), {}};
        bool ok = false;
        qlonglong value = valueInteger(args[0], &ok);
        if (!ok)
            return {false, QStringLiteral("int() argument is not an integer"), {}};
        return {true, QString(), QVariant(value)};
    }
    if (lower == QLatin1String("abs")) {
        if (args.size() != 1)
            return {false, QStringLiteral("abs() requires one argument"), {}};
        bool ok = false;
        qlonglong value = valueInteger(args[0], &ok);
        if (!ok)
            return {false, QStringLiteral("abs() argument is not an integer"), {}};
        return {true, QString(), QVariant(value < 0 ? -value : value)};
    }
    if (lower == QLatin1String("min") || lower == QLatin1String("max")) {
        if (args.size() < 2)
            return {false, QStringLiteral("%1() requires at least two arguments").arg(name), {}};
        bool ok = true;
        qlonglong result = valueInteger(args[0], &ok);
        if (!ok)
            return {false, QStringLiteral("%1() arguments must be integers").arg(name), {}};
        for (int i = 1; i < args.size(); ++i) {
            bool argOk = false;
            qlonglong value = valueInteger(args[i], &argOk);
            if (!argOk)
                return {false, QStringLiteral("%1() arguments must be integers").arg(name), {}};
            result = lower == QLatin1String("min") ? qMin(result, value) : qMax(result, value);
        }
        return {true, QString(), QVariant(result)};
    }
    if (lower == QLatin1String("len") || lower == QLatin1String("length")) {
        if (args.size() != 1)
            return {false, QStringLiteral("len() requires one argument"), {}};
        return {true, QString(), QVariant(qlonglong(args[0].toString().length()))};
    }
    if (lower == QLatin1String("lower") || lower == QLatin1String("lowercase")) {
        if (args.size() != 1)
            return {false, QStringLiteral("lower() requires one argument"), {}};
        return {true, QString(), QVariant(args[0].toString().toLower())};
    }
    if (lower == QLatin1String("upper") || lower == QLatin1String("uppercase")) {
        if (args.size() != 1)
            return {false, QStringLiteral("upper() requires one argument"), {}};
        return {true, QString(), QVariant(args[0].toString().toUpper())};
    }
    if (lower == QLatin1String("trim")) {
        if (args.size() != 1)
            return {false, QStringLiteral("trim() requires one argument"), {}};
        return {true, QString(), QVariant(args[0].toString().trimmed())};
    }
    if (lower == QLatin1String("substring") || lower == QLatin1String("substr")) {
        if (args.size() != 2 && args.size() != 3)
            return {false, QStringLiteral("substring() requires 2 or 3 arguments"), {}};
        bool startOk = false, countOk = true;
        qlonglong start = valueInteger(args[1], &startOk);
        qlonglong count = args.size() == 3 ? valueInteger(args[2], &countOk) : -1;
        if (!startOk || !countOk)
            return {false, QStringLiteral("Substring positions must be integers"), {}};
        const QString text = args[0].toString();
        return {true, QString(), QVariant(args.size() == 3
                                              ? text.mid(int(start), int(count))
                                              : text.mid(int(start)))};
    }
    if (lower == QLatin1String("replace")) {
        if (args.size() != 3)
            return {false, QStringLiteral("replace() requires three arguments"), {}};
        QString text = args[0].toString();
        return {true, QString(), QVariant(text.replace(args[1].toString(), args[2].toString()))};
    }
    if (lower == QLatin1String("contains")) {
        if (args.size() != 2)
            return {false, QStringLiteral("contains() requires two arguments"), {}};
        return {true, QString(), QVariant(args[0].toString().contains(args[1].toString()))};
    }
    if (lower == QLatin1String("startswith")) {
        if (args.size() != 2)
            return {false, QStringLiteral("startswith() requires two arguments"), {}};
        return {true, QString(), QVariant(args[0].toString().startsWith(args[1].toString()))};
    }
    if (lower == QLatin1String("endswith")) {
        if (args.size() != 2)
            return {false, QStringLiteral("endswith() requires two arguments"), {}};
        return {true, QString(), QVariant(args[0].toString().endsWith(args[1].toString()))};
    }
    if (lower == QLatin1String("is_em") || lower == QLatin1String("is_empty") ||
        lower == QLatin1String("isempty")) {
        if (args.size() != 1)
            return {false, QStringLiteral("is_em() requires one argument"), {}};
        return {true, QString(), QVariant(args[0].toString().isEmpty())};
    }
    return {false, QStringLiteral("Unknown function: ") + name, {}};
}

} // namespace

QString tankalaOutputTypeName(TankalaOutputType type)
{
    switch (type) {
    case TankalaOutputType::Any: return QStringLiteral("auto");
    case TankalaOutputType::Integer: return QStringLiteral("integer");
    case TankalaOutputType::String: return QStringLiteral("string");
    case TankalaOutputType::Boolean: return QStringLiteral("boolean");
    }
    return QStringLiteral("integer");
}

TankalaOutputType tankalaOutputTypeFromName(const QString &name)
{
    const QString lower = name.toLower();
    if (lower == QLatin1String("auto") || lower == QLatin1String("any"))
        return TankalaOutputType::Any;
    if (lower == QLatin1String("string")) return TankalaOutputType::String;
    if (lower == QLatin1String("boolean")) return TankalaOutputType::Boolean;
    return TankalaOutputType::Integer;
}

void TankalaEnvironment::setInteger(const QString &name, qlonglong value)
{
    m_values.insert(normalizeName(name), QVariant(value));
}

void TankalaEnvironment::setString(const QString &name, const QString &value)
{
    m_values.insert(normalizeName(name), QVariant(value));
}

void TankalaEnvironment::setBoolean(const QString &name, bool value)
{
    m_values.insert(normalizeName(name), QVariant(value));
}

QVariant TankalaEnvironment::value(const QString &name) const
{
    return m_values.value(normalizeName(name));
}

QStringList TankalaEnvironment::variables() const
{
    return m_values.keys();
}

TankalaResult TankalaLanguage::evaluate(const QString &formula,
                                        const TankalaEnvironment &environment)
{
    const QString text = formula.trimmed();
    if (text.isEmpty())
        return {false, QStringLiteral("Formula is empty"), {}};
    Lexer lexer(text);
    QList<Token> tokens = lexer.all();
    for (const Token &token : tokens) {
        if (token.type == TokenType::End && !token.text.isEmpty())
            return {false, token.text, {}};
    }
    Parser parser(tokens, environment);
    return parser.parse();
}

bool TankalaLanguage::validate(const QString &formula,
                               const TankalaEnvironment &environment,
                               QString *error)
{
    TankalaResult result = evaluate(formula, environment);
    if (!result.ok && error)
        *error = result.error;
    else if (error)
        error->clear();
    return result.ok;
}
