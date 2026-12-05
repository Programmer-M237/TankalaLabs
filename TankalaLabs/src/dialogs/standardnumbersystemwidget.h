#pragma once
#include <QWidget>
#include <QListWidgetItem>
#include <QString>
#include <QList>

#include "../tankalalanguage.h"

class QLineEdit;
class QComboBox;
class QPlainTextEdit;
class QLabel;
class QSpinBox;
class QTabWidget;
class QListWidget;
class QVBoxLayout;

struct Step
{
    QString name;
    bool isValid = false;
    bool isActivated = false;
    QListWidgetItem* item = nullptr;   // owned by the QListWidget, never delete it yourself
};

struct NS
{
    QString name;
    QList<int> bases;
    bool isFractional;
    int numOfDigits;
    int numOfDigitsAfterPoint;
};

struct FNS
{
    QString name;
    QList<int> bases;
    bool isFractional;
    int numOfDigits;
    int numOfDigitsAfterPoint;
    QList<TankalaDynamicProperty> dynamicProperties;
};

namespace Ui {
class StandardNumberSystemWidget;
}

class StandardNumberSystemWidget : public QWidget {
    Q_OBJECT
public:
    explicit StandardNumberSystemWidget(QWidget *parent = nullptr, bool mixedRadix = false);
    ~StandardNumberSystemWidget();

    void activateAndDeactivateSteps();

protected:
    void addMixedRadixStepSpacer();

private slots:
    void onFunctionalCheckBoxClicked();
    void onListWidgetItemSelectionChange();
    void onNameEnteredInLineEdit();
    void onNumberSystemFieldsChanged();   // radix bases / digits / fractional point changed
    void syncDigitControls();             // keeps the "after the point" controls consistent
    void createObject();
    void updateRadixBaseCount(int count);
    void updateDynamicPropertyCount(int count);
    void selectDynamicProperty(int row);
    void saveDynamicPropertyEditor();
    void validateDynamicProperties();
    void debugDynamicFormula();
    void fixCommonFormulaIssues();
    void refreshPropertyBlocks();

private:
    Ui::StandardNumberSystemWidget *ui;

    bool m_isMixedRadix = false;
    bool is_functional = false; // Whether the user wants a functional object or not
    bool isValid = false;
    QWidget *m_dynamicPropertiesPage = nullptr;
    QListWidget *m_dynamicPropertyList = nullptr;
    QLineEdit *m_dynamicPropertyName = nullptr;
    QComboBox *m_dynamicOutputType = nullptr;
    QPlainTextEdit *m_dynamicFormula = nullptr;
    QLabel *m_dynamicValidationLabel = nullptr;
    QLabel *m_dynamicDebugOutput = nullptr;
    QSpinBox *m_dynamicPropertyCount = nullptr;
    QTabWidget *m_formulaBlocks = nullptr;
    QList<TankalaDynamicProperty> m_dynamicProperties;
    int m_selectedDynamicProperty = -1;
    QVBoxLayout *m_radixBasesLayout = nullptr;
    QList<QWidget *> m_radixBaseRows;
    QList<QSpinBox *> m_radixBaseSpins;
    QList<int> m_radixBaseValues;

    // Steps definition
    Step STEP_1 = {"Identity", false, true, nullptr};
    Step STEP_2 = {"Number System", false, false, nullptr};
    Step STEP_3 = {"Dynamic Properties", false, false, nullptr};

    // Must be declared AFTER the three steps above (members initialize in order)
    QList<Step*> steps = { &STEP_1, &STEP_2, &STEP_3 };

    struct NS collectData();
    struct FNS collectFunctionalData() const;
    QList<int> collectRadixBases() const;
    TankalaEnvironment sampleEnvironment() const;

    // Live validation. Re-run on every change; the Create button follows the result.
    bool nameIsFree() const;              // non-empty (trimmed) and not used by another NS
    bool numberSystemFieldsAreValid() const;
};
