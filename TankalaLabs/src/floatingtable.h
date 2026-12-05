// floatingtable.h
#pragma once
#include <QFrame>

class QAbstractItemModel;
class QTableView;

class FloatingTable : public QFrame {
    Q_OBJECT
public:
    // The table shows `model` (e.g. a GeneratorTableModel). The window takes
    // ownership of a model that has no parent yet. model may be null (empty table).
    FloatingTable(const QString &entityName, QAbstractItemModel *model, QWidget *parent = nullptr);
    FloatingTable(const QString &entityName, QWidget *parent = nullptr);   // no model (used by file load)

    void setMinimized(bool mini);
    QString entityName() const { return m_name; }

    // For zoom: we save the 100% geometry
    void setBaseGeometry(const QRect &r) { m_baseGeometry = r; }
    QRect baseGeometry() const { return m_baseGeometry; }
    void applyZoom(double zoom);

    // For save / load to text file
    QString toTextLine() const; // "Binary|50|50|320|240"
    static FloatingTable* fromTextLine(const QString &line, QWidget *parent);

    QTableView* tableView() { return m_table; }
    QAbstractItemModel* model() const;

    // A roomy, full-size view of this table for a tab. It shares the model, so edits show in both.
    QWidget* createDetailView(QWidget *parent = nullptr);

signals:
    void closed(FloatingTable *self);
    void hiddenRequested(FloatingTable *self);
    void maximizeRequested(FloatingTable *self);

private:
    void resizeEvent(QResizeEvent *e) override;
    void mousePressEvent(QMouseEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;

    QString m_name;
    QWidget *m_body = nullptr;
    QWidget *m_grip = nullptr;      // resize handle, bottom-right corner
    QTableView *m_table = nullptr;
    QPoint m_dragOffset;
    QRect m_baseGeometry;
    double m_zoom = 1.0;
    bool m_minimized = false;
    bool m_dragging = false;
};
