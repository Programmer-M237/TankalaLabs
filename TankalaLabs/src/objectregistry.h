#pragma once

#include <QHash>
#include <QList>
#include <QObject>
#include <QString>
#include <QStringList>

#include "maths.h"
#include "tankalalanguage.h"

#include <memory>
#include <optional>
#include <type_traits>
#include <utility>

// ============================================================================
//  Object types -- abbreviations used everywhere in the code
//
//    CS    = Combinatorial Structure
//    FCS   = Functional Combinatorial Structure
//    NS    = Number System
//    FNS   = Functional Number System
//    EV    = Event
//    SEV   = Sub Event
//    COND  = Condition
// ============================================================================
enum class ObjectType {
    CS,     // Combinatorial Structure
    FCS,    // Functional Combinatorial Structure
    NS,     // Number System
    FNS,    // Functional Number System
    EV,     // Event
    SEV,    // Sub Event
    COND    // Condition
};

inline constexpr ObjectType kAllObjectTypes[] = {
    ObjectType::CS,
    ObjectType::FCS,
    ObjectType::NS,
    ObjectType::FNS,
    ObjectType::EV,
    ObjectType::SEV,
    ObjectType::COND,
};

QString objectTypeToString(ObjectType type);   // abbreviation: "CS", "FCS", ...
QString objectTypeFullName(ObjectType type);   // "Combinatorial Structure", ...

// ============================================================================
//  Identity of an object inside the registry: (type, name)
//  - Different types may share the same name.
//  - Names are CASE-SENSITIVE: "Alpha" and "alpha" are two different names.
// ============================================================================
struct ObjectKey {
    ObjectType type;
    QString name;

    friend bool operator==(const ObjectKey &a, const ObjectKey &b)
    {
        return a.type == b.type && a.name == b.name;
    }
    friend size_t qHash(const ObjectKey &k, size_t seed = 0)
    {
        return qHashMulti(seed, static_cast<int>(k.type), k.name);
    }
};

// ============================================================================
//  Common base of every struct template.
//  Gives the registry one pointer type to own, while each concrete struct
//  below carries its own data. type and name are read-only for users; the
//  registry manages them (use ObjectRegistry::rename to change a name).
// ============================================================================
class ObjectBase {
public:
    virtual ~ObjectBase() = default;

    ObjectBase(const ObjectBase &) = delete;
    ObjectBase &operator=(const ObjectBase &) = delete;

    // Filled in automatically when an instance is created: every struct
    // below inherits them, so each instance knows its own name and type.
    ObjectType type() const { return m_type; }
    const QString &name() const { return m_name; }
    QString typeAbbr() const { return objectTypeToString(m_type); }       // "NS"
    QString typeFullName() const { return objectTypeFullName(m_type); }   // "Number System"

protected:
    ObjectBase(ObjectType type, QString name)
        : m_type(type), m_name(std::move(name)) {}

private:
    friend class ObjectRegistry;
    ObjectType m_type;
    QString m_name;
};

// ============================================================================
//  STRUCT TEMPLATES  -- fill in the data members of each one.
//  Each struct must:
//    * expose  static constexpr ObjectType kType
//    * have a constructor taking the name (extra parameters are allowed, they
//      are forwarded by ObjectRegistry::create<T>(name, args...))
// ============================================================================

// CS -- Combinatorial Structure
struct CSData : ObjectBase {
    static constexpr ObjectType kType = ObjectType::CS;
    explicit CSData(QString name) : ObjectBase(kType, std::move(name)) {}

    // Already in every instance, set automatically at creation (from ObjectBase):
    //   name()          -> the registry name of the owning object
    //   type()          -> its ObjectType
    //   typeAbbr()      -> its abbreviation, e.g. "NS"
    //   typeFullName()  -> its full meaning, e.g. "Number System"
    // TODO: data members
};

// FCS -- Functional Combinatorial Structure
struct FCSData : ObjectBase {
    static constexpr ObjectType kType = ObjectType::FCS;
    explicit FCSData(QString name) : ObjectBase(kType, std::move(name)) {}

    // Already in every instance, set automatically at creation (from ObjectBase):
    //   name()          -> the registry name of the owning object
    //   type()          -> its ObjectType
    //   typeAbbr()      -> its abbreviation, e.g. "NS"
    //   typeFullName()  -> its full meaning, e.g. "Number System"
    // TODO: data members
};

// NS -- Number System
//   Created as   registry.create<NSData>(name, radixBases, numOfDigits, isFractional, numOfDigitsAfterPoint)
//   The object is fully built (data + generator) BEFORE the registry announces it
//   with objectAdded, so every listener sees a complete object.
struct NSData : ObjectBase {
    static constexpr ObjectType kType = ObjectType::NS;

    NSData(QString name, QList<int> radixBases_, int numOfDigits_,
           bool isFractional_, int numOfDigitsAfterPoint_)
        : ObjectBase(kType, std::move(name))
        , radixBases(std::move(radixBases_))
        , numOfDigits(numOfDigits_)
        , isFractional(isFractional_ && numOfDigitsAfterPoint_ > 0)
        , numOfDigitsAfterPoint(isFractional_ ? numOfDigitsAfterPoint_ : 0)
    {
        generator = std::make_shared<const NSGenerator>(
            radixBases, numOfDigits, numOfDigitsAfterPoint);
        Properties = generator->digitProperties();
    }

    // Already in every instance, set automatically at creation (from ObjectBase):
    //   name(), type(), typeAbbr(), typeFullName()

    // Declaration order matters: the generator is built from the values above.
    QList<int> radixBases;
    int numOfDigits;
    bool isFractional;
    int numOfDigitsAfterPoint;      // 0 when the system is not fractional

    // One property name per digit column. The fractional point is not a property.
    QStringList Properties;

    // The on-the-fly algorithm of this object. Shared (read-only) with every table showing it.
    std::shared_ptr<const NSGenerator> generator;
};

// FNS -- Functional Number System
struct FNSData : ObjectBase {
    static constexpr ObjectType kType = ObjectType::FNS;
    FNSData(QString name, QList<int> radixBases_, int numOfDigits_, bool isFractional_,
            int numOfDigitsAfterPoint_,
            QList<TankalaDynamicProperty> dynamicProperties_)
        : ObjectBase(kType, std::move(name))
        , radixBases(std::move(radixBases_))
        , numOfDigits(numOfDigits_)
        , isFractional(isFractional_ && numOfDigitsAfterPoint_ > 0)
        , numOfDigitsAfterPoint(isFractional_ ? numOfDigitsAfterPoint_ : 0)
        , dynamicProperties(std::move(dynamicProperties_))
    {
        generator = std::make_shared<const NSGenerator>(
            radixBases, numOfDigits, numOfDigitsAfterPoint, dynamicProperties);
        Properties = generator->digitProperties();
    }

    QList<int> radixBases;
    int numOfDigits;
    bool isFractional;
    int numOfDigitsAfterPoint;
    QStringList Properties;
    QList<TankalaDynamicProperty> dynamicProperties;
    std::shared_ptr<const NSGenerator> generator;
};

// EV -- Event
struct EVData : ObjectBase {
    static constexpr ObjectType kType = ObjectType::EV;
    explicit EVData(QString name) : ObjectBase(kType, std::move(name)) {}

    // Already in every instance, set automatically at creation (from ObjectBase):
    //   name()          -> the registry name of the owning object
    //   type()          -> its ObjectType
    //   typeAbbr()      -> its abbreviation, e.g. "NS"
    //   typeFullName()  -> its full meaning, e.g. "Number System"
    // TODO: data members
};

// SEV -- Sub Event
struct SEVData : ObjectBase {
    static constexpr ObjectType kType = ObjectType::SEV;
    explicit SEVData(QString name) : ObjectBase(kType, std::move(name)) {}

    // Already in every instance, set automatically at creation (from ObjectBase):
    //   name()          -> the registry name of the owning object
    //   type()          -> its ObjectType
    //   typeAbbr()      -> its abbreviation, e.g. "NS"
    //   typeFullName()  -> its full meaning, e.g. "Number System"
    // TODO: data members
};

// COND -- Condition
struct CONDData : ObjectBase {
    static constexpr ObjectType kType = ObjectType::COND;
    explicit CONDData(QString name) : ObjectBase(kType, std::move(name)) {}

    // Already in every instance, set automatically at creation (from ObjectBase):
    //   name()          -> the registry name of the owning object
    //   type()          -> its ObjectType
    //   typeAbbr()      -> its abbreviation, e.g. "NS"
    //   typeFullName()  -> its full meaning, e.g. "Number System"
    // TODO: data members
};

// ============================================================================
//  ObjectRegistry -- singleton owning every object of the app.
//
//  (type, name) -> pointer to the struct instance. Names are case-sensitive.
//  The registry owns the objects: pointers it hands out stay valid until the
//  object is removed (remove / removeAllOfType / clear) or the app exits.
//
//  GUI-thread only. There are no locks; instead, debug builds assert if a
//  call comes from another thread than the one that first called instance().
//  => call ObjectRegistry::instance() once early in main().
// ============================================================================
class ObjectRegistry : public QObject {
    Q_OBJECT

public:
    // The one and only instance (created on first call).
    static ObjectRegistry &instance();

    ObjectRegistry(const ObjectRegistry &) = delete;
    ObjectRegistry &operator=(const ObjectRegistry &) = delete;
    ObjectRegistry(ObjectRegistry &&) = delete;
    ObjectRegistry &operator=(ObjectRegistry &&) = delete;

    // ------------------------------------------------------------------ Create
    // Builds a T(name, args...) and registers it. Returns the pointer, or
    // nullptr if the name is empty or (T::kType, name) already exists.
    template <class T, class... Args>
    T *create(const QString &name, Args &&...args)
    {
        static_assert(std::is_base_of_v<ObjectBase, T>, "T must derive from ObjectBase");
        if (name.isEmpty() || exists(T::kType, name))
            return nullptr;
        return static_cast<T *>(add(std::make_unique<T>(name, std::forward<Args>(args)...)));
    }

    // Registers an object built elsewhere (registry takes ownership).
    // Returns nullptr (and destroys obj) if the name is empty or the key exists.
    ObjectBase *add(std::unique_ptr<ObjectBase> obj);

    // ------------------------------------------------------------------ Exists
    // Does an object of this type with this name exist?   e.g. exists(ObjectType::NS, "Base10")
    bool exists(ObjectType type, const QString &name) const;

    template <class T>
    bool exists(const QString &name) const { return exists(T::kType, name); }   // exists<NSData>("Base10")

    // Does this name exist in at least one type?
    bool nameExists(const QString &name) const;

    // Which types have an object with this name? (enum order)
    QList<ObjectType> typesWithName(const QString &name) const;

    // Is this pointer (memory location) owned by the registry?
    bool contains(const ObjectBase *ptr) const;

    // -------------------------------------------------------------------- Read
    // By (type, name). nullptr if absent.
    ObjectBase *find(ObjectType type, const QString &name) const;

    template <class T>
    T *get(const QString &name) const
    {
        static_assert(std::is_base_of_v<ObjectBase, T>, "T must derive from ObjectBase");
        return static_cast<T *>(find(T::kType, name));  // safe: key type == T::kType
    }

    // Key (type + name) of an object from its memory location.
    std::optional<ObjectKey> keyOf(const ObjectBase *ptr) const;

    // All objects carrying this name, whatever their type (enum order).
    QList<ObjectBase *> byName(const QString &name) const;

    // All objects of a type, sorted by name (A-Z, case ignored for ordering only).
    QList<ObjectBase *> byType(ObjectType type) const;

    template <class T>
    QList<T *> byType() const
    {
        static_assert(std::is_base_of_v<ObjectBase, T>, "T must derive from ObjectBase");
        QList<T *> out;
        for (ObjectBase *o : byType(T::kType))
            out.append(static_cast<T *>(o));
        return out;
    }

    // Names of a type, sorted (A-Z, case ignored for ordering only).
    QStringList names(ObjectType type) const;

    // Everything, grouped by type (enum order), sorted by name inside a type.
    QList<ObjectBase *> all() const;

    qsizetype count() const;
    qsizetype count(ObjectType type) const;

    // ------------------------------------------------------------------ Update
    // Renames within the same type. False if old doesn't exist, new is empty,
    // new == old, or new is already used in that type. The pointer is unchanged.
    bool rename(ObjectType type, const QString &oldName, const QString &newName);

    // ------------------------------------------------------------------ Delete
    // Destroys the object; any pointer to it becomes dangling.
    bool remove(ObjectType type, const QString &name);
    bool remove(const ObjectBase *ptr);
    qsizetype removeAllOfType(ObjectType type);   // returns how many were removed
    void clear();

signals:
    void objectAdded(ObjectType type, const QString &name);
    void objectRemoved(ObjectType type, const QString &name);   // emitted after destruction
    void objectRenamed(ObjectType type, const QString &oldName, const QString &newName);
    void cleared();

private:
    ObjectRegistry() = default;
    ~ObjectRegistry() override;

    void checkThread() const;   // debug assert: registry used from its own thread only

    // QHash must be copyable, so it cannot hold unique_ptr: the registry owns
    // the raw pointers and deletes them in remove / clear / destructor.
    QHash<ObjectKey, ObjectBase *> m_objects;                  // (type, name) -> owned object
    QHash<const ObjectBase *, ObjectKey> m_reverse;            // memory location -> key
};
