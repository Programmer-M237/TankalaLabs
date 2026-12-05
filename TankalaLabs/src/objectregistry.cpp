#include "objectregistry.h"

#include <QThread>

#include <algorithm>

namespace {
// Display order: A-Z ignoring case; exact comparison breaks ties ("a" before "A" is irrelevant, only stable).
bool nameLess(const QString &a, const QString &b)
{
    const int c = a.compare(b, Qt::CaseInsensitive);
    return c != 0 ? c < 0 : a < b;
}
} // namespace

QString objectTypeToString(ObjectType type)
{
    switch (type) {
    case ObjectType::CS:   return QStringLiteral("CS");
    case ObjectType::FCS:  return QStringLiteral("FCS");
    case ObjectType::NS:   return QStringLiteral("NS");
    case ObjectType::FNS:  return QStringLiteral("FNS");
    case ObjectType::EV:   return QStringLiteral("EV");
    case ObjectType::SEV:  return QStringLiteral("SEV");
    case ObjectType::COND: return QStringLiteral("COND");
    }
    return QStringLiteral("?");
}

QString objectTypeFullName(ObjectType type)
{
    switch (type) {
    case ObjectType::CS:   return QStringLiteral("Combinatorial Structure");
    case ObjectType::FCS:  return QStringLiteral("Functional Combinatorial Structure");
    case ObjectType::NS:   return QStringLiteral("Number System");
    case ObjectType::FNS:  return QStringLiteral("Functional Number System");
    case ObjectType::EV:   return QStringLiteral("Event");
    case ObjectType::SEV:  return QStringLiteral("Sub Event");
    case ObjectType::COND: return QStringLiteral("Condition");
    }
    return QStringLiteral("Unknown");
}

ObjectRegistry &ObjectRegistry::instance()
{
    static ObjectRegistry registry;
    return registry;
}

ObjectRegistry::~ObjectRegistry()
{
    qDeleteAll(m_objects);
}

void ObjectRegistry::checkThread() const
{
    Q_ASSERT_X(QThread::currentThread() == thread(), "ObjectRegistry",
               "ObjectRegistry used from a thread other than the one that created it");
}

// ---------------------------------------------------------------------- Create
ObjectBase *ObjectRegistry::add(std::unique_ptr<ObjectBase> obj)
{
    checkThread();
    if (!obj || obj->name().isEmpty())
        return nullptr;

    const ObjectKey key{obj->type(), obj->name()};
    if (m_objects.contains(key))
        return nullptr;

    ObjectBase *raw = obj.release();   // registry owns it from here
    m_reverse.insert(raw, key);
    m_objects.insert(key, raw);
    emit objectAdded(key.type, key.name);
    return raw;
}

// ---------------------------------------------------------------------- Exists
bool ObjectRegistry::exists(ObjectType type, const QString &name) const
{
    checkThread();
    return m_objects.contains(ObjectKey{type, name});
}

bool ObjectRegistry::nameExists(const QString &name) const
{
    for (ObjectType t : kAllObjectTypes)
        if (exists(t, name))
            return true;
    return false;
}

QList<ObjectType> ObjectRegistry::typesWithName(const QString &name) const
{
    QList<ObjectType> out;
    for (ObjectType t : kAllObjectTypes)
        if (exists(t, name))
            out.append(t);
    return out;
}

bool ObjectRegistry::contains(const ObjectBase *ptr) const
{
    checkThread();
    return m_reverse.contains(ptr);
}

// ------------------------------------------------------------------------ Read
ObjectBase *ObjectRegistry::find(ObjectType type, const QString &name) const
{
    checkThread();
    const auto it = m_objects.constFind(ObjectKey{type, name});
    return it == m_objects.constEnd() ? nullptr : it.value();
}

std::optional<ObjectKey> ObjectRegistry::keyOf(const ObjectBase *ptr) const
{
    checkThread();
    const auto it = m_reverse.constFind(ptr);
    if (it == m_reverse.constEnd())
        return std::nullopt;
    return it.value();
}

QList<ObjectBase *> ObjectRegistry::byName(const QString &name) const
{
    QList<ObjectBase *> out;
    for (ObjectType t : kAllObjectTypes)
        if (ObjectBase *o = find(t, name))
            out.append(o);
    return out;
}

QList<ObjectBase *> ObjectRegistry::byType(ObjectType type) const
{
    checkThread();
    QList<ObjectBase *> out;
    for (auto it = m_objects.cbegin(); it != m_objects.cend(); ++it)
        if (it.key().type == type)
            out.append(it.value());
    std::sort(out.begin(), out.end(), [](const ObjectBase *a, const ObjectBase *b) {
        return nameLess(a->name(), b->name());
    });
    return out;
}

QStringList ObjectRegistry::names(ObjectType type) const
{
    checkThread();
    QStringList out;
    for (auto it = m_objects.cbegin(); it != m_objects.cend(); ++it)
        if (it.key().type == type)
            out.append(it.key().name);
    std::sort(out.begin(), out.end(), nameLess);
    return out;
}

QList<ObjectBase *> ObjectRegistry::all() const
{
    QList<ObjectBase *> out;
    out.reserve(m_objects.size());
    for (ObjectType t : kAllObjectTypes)
        out.append(byType(t));
    return out;
}

qsizetype ObjectRegistry::count() const
{
    checkThread();
    return m_objects.size();
}

qsizetype ObjectRegistry::count(ObjectType type) const
{
    checkThread();
    qsizetype n = 0;
    for (auto it = m_objects.cbegin(); it != m_objects.cend(); ++it)
        if (it.key().type == type)
            ++n;
    return n;
}

// ---------------------------------------------------------------------- Update
bool ObjectRegistry::rename(ObjectType type, const QString &oldName, const QString &newName)
{
    checkThread();
    if (newName.isEmpty() || newName == oldName)
        return false;

    auto it = m_objects.find(ObjectKey{type, oldName});
    if (it == m_objects.end() || m_objects.contains(ObjectKey{type, newName}))
        return false;

    ObjectBase *raw = it.value();
    m_objects.erase(it);

    raw->m_name = newName;
    const ObjectKey newKey{type, newName};
    m_reverse[raw] = newKey;
    m_objects.insert(newKey, raw);

    emit objectRenamed(type, oldName, newName);
    return true;
}

// ---------------------------------------------------------------------- Delete
bool ObjectRegistry::remove(ObjectType type, const QString &name)
{
    checkThread();
    auto it = m_objects.find(ObjectKey{type, name});
    if (it == m_objects.end())
        return false;

    ObjectBase *raw = it.value();
    m_reverse.remove(raw);
    m_objects.erase(it);
    delete raw;
    emit objectRemoved(type, name);
    return true;
}

bool ObjectRegistry::remove(const ObjectBase *ptr)
{
    const auto key = keyOf(ptr);
    if (!key)
        return false;
    return remove(key->type, key->name);
}

qsizetype ObjectRegistry::removeAllOfType(ObjectType type)
{
    const QStringList toRemove = names(type);
    for (const QString &n : toRemove)
        remove(type, n);
    return toRemove.size();
}

void ObjectRegistry::clear()
{
    checkThread();
    if (m_objects.isEmpty())
        return;
    m_reverse.clear();
    qDeleteAll(m_objects);
    m_objects.clear();
    emit cleared();
}
