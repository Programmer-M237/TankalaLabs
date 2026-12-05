#pragma once

#include <QHash>
#include <QString>
#include <QStringList>
#include <QVariant>

#include <memory>

enum class TankalaOutputType {
    Any,
    Integer,
    String,
    Boolean
};

QString tankalaOutputTypeName(TankalaOutputType type);
TankalaOutputType tankalaOutputTypeFromName(const QString &name);

struct TankalaDynamicProperty {
    QString name;
    TankalaOutputType outputType = TankalaOutputType::Any;
    QString formula;
};

class TankalaEnvironment {
public:
    void setInteger(const QString &name, qlonglong value);
    void setString(const QString &name, const QString &value);
    void setBoolean(const QString &name, bool value);
    QVariant value(const QString &name) const;
    QStringList variables() const;

private:
    QHash<QString, QVariant> m_values;
};

struct TankalaResult {
    bool ok = false;
    QString error;
    QVariant value;
};

class TankalaLanguage {
public:
    static TankalaResult evaluate(const QString &formula,
                                  const TankalaEnvironment &environment);
    static bool validate(const QString &formula,
                         const TankalaEnvironment &environment,
                         QString *error = nullptr);
};
