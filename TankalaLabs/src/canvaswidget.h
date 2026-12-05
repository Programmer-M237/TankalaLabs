// canvaswidget.h
#pragma once
#include <QScrollArea>

class QAbstractItemModel;
class FloatingTable;
class CanvasWidget;
class QResizeEvent;
class QShowEvent;

class CanvasScrollArea : public QScrollArea {
    Q_OBJECT
public:
    explicit CanvasScrollArea(QWidget *parent = nullptr);
    CanvasWidget* canvas() const;

protected:
    void resizeEvent(QResizeEvent *event) override;
    void showEvent(QShowEvent *event) override;
    void wheelEvent(QWheelEvent *e) override;
    void mousePressEvent(QMouseEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;

private:
    void ensureCanvasMargins();

    QPoint m_lastPanPoint;
    bool m_panning = false;
    bool m_extendingCanvas = false;
};

class CanvasWidget : public QWidget {
    Q_OBJECT
public:
    explicit CanvasWidget(QWidget *parent = nullptr);

    // Manipulations
    FloatingTable* addEntity(const QString &name, QPoint pos = QPoint(50, 50));
    // pos is in 100%-zoom canvas coordinates. The table shows `model` and owns it.
    FloatingTable* addEntity(const QString &name, QAbstractItemModel *model, QPoint pos);
    FloatingTable* addEntityFromFile(const QString &filePath); // file name = entity name
    void removeEntity(FloatingTable *t);
    void hideEntity(FloatingTable *t);
    void showAllHidden();

    // Zoom
    void setZoom(double zoom);
    double zoom() const { return m_zoom; }
    void zoomIn();
    void zoomOut();
    void resetZoom();
    void extendCanvas(int left, int top, int right, int bottom);
    QSize baseCanvasSize() const { return m_baseCanvasSize; }

    // Save / Load to text file
    bool saveToTextFile(const QString &filePath);
    bool loadFromTextFile(const QString &filePath);

signals:
    void entityMaximizeRequested(FloatingTable *t);   // the window's maximize button was clicked
    void entityRemoved(FloatingTable *t);             // the entity is going away (closed or reloaded)

protected:
    void paintEvent(QPaintEvent *e) override;

private:
    void wireEntity(FloatingTable *t);   // connects a window's buttons to the canvas
    double m_zoom = 1.0;
    QList<FloatingTable*> m_hidden;
    QSize m_baseCanvasSize = QSize(2000, 2000);
};
