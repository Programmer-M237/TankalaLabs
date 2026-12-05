#include "standardnumbersystemwidget.h"
#include "ui_standardnumbersystemwidget.h"
#include "../objectregistry.h"
#include "../maths.h"

#include <QSignalBlocker>
#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSpinBox>
#include <QTabWidget>
#include <QTextCursor>
#include <QListWidget>
#include <QSpacerItem>
#include <QRegularExpression>
#include <QSet>

StandardNumberSystemWidget::StandardNumberSystemWidget(QWidget *parent, bool mixedRadix)
    : QWidget(parent)
    , ui(new Ui::StandardNumberSystemWidget)
    , m_isMixedRadix(mixedRadix)
{
    ui->setupUi(this);
    ui->label->setText(m_isMixedRadix ? QStringLiteral("Selection ID: 02")
                                      : QStringLiteral("Selection ID: 01"));
    ui->frame_4->setVisible(!m_isMixedRadix);
    ui->radixBasesGroupBox->setVisible(m_isMixedRadix);
    m_radixBasesLayout = ui->radixBasesRowsLayout;

    // Step list: constant width. Stacked pages: take ALL the remaining space.
    // setFixedWidth = min and max at once, so no size hint or style can change it.
    ui->listWidget->setFixedWidth(200);
    ui->listWidget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    ui->stackedWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    if (auto *row = qobject_cast<QHBoxLayout *>(ui->frame_2->layout())) {
        row->setStretch(0, 0);   // step list never takes extra space
        row->setStretch(1, 1);   // stacked pages take all of it
    }

    // Is object functional
    connect(ui->checkBox, &QCheckBox::toggled,
            this, &StandardNumberSystemWidget::onFunctionalCheckBoxClicked);

    ui->label_4->hide();

    // Set Step 2 spin boxes ranges
    ui->spinBox->setRange(1, 1000);     // base 1 has one available digit form
    ui->spinBox->setValue(2);
    ui->spinBox_2->setRange(1, 1000);

    // Connections
    connect(ui->listWidget, &QListWidget::itemSelectionChanged, this, &StandardNumberSystemWidget::onListWidgetItemSelectionChange);
    connect(ui->lineEdit, &QLineEdit::textChanged, this, &StandardNumberSystemWidget::onNameEnteredInLineEdit);
    connect(ui->checkBox_2, &QCheckBox::toggled, this, &StandardNumberSystemWidget::syncDigitControls);
    connect(ui->spinBox_2, &QSpinBox::valueChanged, this, &StandardNumberSystemWidget::syncDigitControls);

    // Every field of step 2 re-validates the whole form
    connect(ui->spinBox,   &QSpinBox::valueChanged,   this, &StandardNumberSystemWidget::onNumberSystemFieldsChanged);
    connect(ui->spinBox_2, &QSpinBox::valueChanged,   this, &StandardNumberSystemWidget::onNumberSystemFieldsChanged);
    connect(ui->spinBox_3, &QSpinBox::valueChanged,   this, &StandardNumberSystemWidget::onNumberSystemFieldsChanged);
    connect(ui->checkBox_2, &QCheckBox::toggled,      this, &StandardNumberSystemWidget::onNumberSystemFieldsChanged);
    connect(ui->radixCountSpinBox, qOverload<int>(&QSpinBox::valueChanged),
            this, &StandardNumberSystemWidget::updateRadixBaseCount);
    connect(ui->pushButton, &QPushButton::clicked, this, &StandardNumberSystemWidget::createObject);

    // This connections have to be after all connections
    connect(ui->lineEdit, &QLineEdit::textChanged, this, &StandardNumberSystemWidget::activateAndDeactivateSteps);

    // Create every item ONCE. Passing the list widget as the parent adds the
    // item to the list, and the list widget owns it from then on.
    for (Step* step : steps) {
        step->item = new QListWidgetItem(step->name, ui->listWidget);
    }

    // STEP_3 only appears in functional mode
    STEP_3.item->setHidden(true);

    m_dynamicPropertiesPage = new QWidget(ui->stackedWidget);
    m_dynamicPropertiesPage->setObjectName("DynamicProperties");
    ui->stackedWidget->addWidget(m_dynamicPropertiesPage);

    auto *pageLayout = new QVBoxLayout(m_dynamicPropertiesPage);
    pageLayout->setContentsMargins(12, 12, 12, 12);
    pageLayout->setSpacing(8);

    auto *title = new QLabel(QStringLiteral("Dynamic Properties"), m_dynamicPropertiesPage);
    title->setStyleSheet(QStringLiteral("font-weight: bold; font-size: 20px;"));
    pageLayout->addWidget(title);

    auto *countRow = new QHBoxLayout;
    countRow->addWidget(new QLabel(QStringLiteral("Number of dynamic properties"),
                                   m_dynamicPropertiesPage));
    m_dynamicPropertyCount = new QSpinBox(m_dynamicPropertiesPage);
    m_dynamicPropertyCount->setObjectName(QStringLiteral("dynamicPropertyCount"));
    m_dynamicPropertyCount->setRange(1, 100);
    countRow->addWidget(m_dynamicPropertyCount);
    auto *addProperty = new QPushButton(QStringLiteral("+ Add Property"), m_dynamicPropertiesPage);
    countRow->addWidget(addProperty);
    countRow->addStretch();
    pageLayout->addLayout(countRow);

    auto *contentRow = new QHBoxLayout;
    contentRow->setSpacing(8);
    m_dynamicPropertyList = new QListWidget(m_dynamicPropertiesPage);
    m_dynamicPropertyList->setObjectName(QStringLiteral("dynamicPropertyList"));
    m_dynamicPropertyList->setMinimumWidth(170);
    m_dynamicPropertyList->setMaximumWidth(260);
    contentRow->addWidget(m_dynamicPropertyList, 2);

    auto *editor = new QWidget(m_dynamicPropertiesPage);
    auto *editorLayout = new QVBoxLayout(editor);
    editorLayout->setContentsMargins(0, 0, 0, 0);

    auto *propertyRow = new QHBoxLayout;
    propertyRow->addWidget(new QLabel(QStringLiteral("Dynamic Property"), editor));
    m_dynamicPropertyName = new QLineEdit(editor);
    m_dynamicPropertyName->setObjectName(QStringLiteral("dynamicPropertyName"));
    m_dynamicPropertyName->setPlaceholderText(QStringLiteral("Property name"));
    propertyRow->addWidget(m_dynamicPropertyName, 1);
    propertyRow->addWidget(new QLabel(QStringLiteral("Output type"), editor));
    m_dynamicOutputType = new QComboBox(editor);
    m_dynamicOutputType->setObjectName(QStringLiteral("dynamicOutputType"));
    m_dynamicOutputType->addItems({QStringLiteral("auto"), QStringLiteral("integer"),
                                   QStringLiteral("string"), QStringLiteral("boolean")});
    propertyRow->addWidget(m_dynamicOutputType);
    editorLayout->addLayout(propertyRow);

    m_formulaBlocks = new QTabWidget(editor);
    m_formulaBlocks->setMinimumWidth(190);
    m_formulaBlocks->setMaximumWidth(250);
    const QList<QPair<QString, QStringList>> blockSets = {
        {QStringLiteral("Props"), {}},
        {QStringLiteral("Ops"), {QStringLiteral("+"), QStringLiteral("-"), QStringLiteral("*"),
                                  QStringLiteral("/"), QStringLiteral("%"), QStringLiteral("=="),
                                  QStringLiteral("!="), QStringLiteral("<"), QStringLiteral("<="),
                                  QStringLiteral(">"), QStringLiteral(">="), QStringLiteral("&&"),
                                  QStringLiteral("||"), QStringLiteral("!"), QStringLiteral("("),
                                  QStringLiteral(")"), QStringLiteral("?"), QStringLiteral(":")}},
        {QStringLiteral("Funcs"), {QStringLiteral("str()"), QStringLiteral("int()"),
                                    QStringLiteral("len()"), QStringLiteral("lower()"),
                                    QStringLiteral("upper()"), QStringLiteral("trim()"),
                                    QStringLiteral("contains()"), QStringLiteral("startswith()"),
                                    QStringLiteral("endswith()"), QStringLiteral("replace()"),
                                    QStringLiteral("substr()"), QStringLiteral("is_empty()")}},
        {QStringLiteral("Templates"), {QStringLiteral("if C1 == 0 then \"value\" else C1"),
                                        QStringLiteral("C1 + C2"), QStringLiteral("str(C1)")}}
    };
    for (const auto &blockSet : blockSets) {
        auto *items = new QListWidget(m_formulaBlocks);
        items->addItems(blockSet.second);
        m_formulaBlocks->addTab(items, blockSet.first);
        connect(items, &QListWidget::itemClicked, this, [this](QListWidgetItem *item) {
            if (!item || !m_dynamicFormula)
                return;
            m_dynamicFormula->insertPlainText(item->text());
            m_dynamicFormula->setFocus();
            saveDynamicPropertyEditor();
        });
    }

    m_dynamicFormula = new QPlainTextEdit(editor);
    m_dynamicFormula->setObjectName(QStringLiteral("dynamicFormula"));
    m_dynamicFormula->setPlaceholderText(
        QStringLiteral("Example: if C1 == 0 then \"Powerful\" else str(C1 + C2)"));
    auto *formulaRow = new QHBoxLayout;
    auto *palettePanel = new QWidget(editor);
    auto *paletteLayout = new QVBoxLayout(palettePanel);
    paletteLayout->setContentsMargins(0, 0, 0, 0);
    auto *blocksLabel = new QLabel(QStringLiteral("Blocks (click to insert)"), palettePanel);
    blocksLabel->setStyleSheet(QStringLiteral("font-weight: bold;"));
    paletteLayout->addWidget(blocksLabel);
    paletteLayout->addWidget(m_formulaBlocks, 1);
    formulaRow->addWidget(palettePanel);
    auto *formulaEditor = new QWidget(editor);
    auto *formulaEditorLayout = new QVBoxLayout(formulaEditor);
    formulaEditorLayout->setContentsMargins(0, 0, 0, 0);
    auto *formulaLabel = new QLabel(QStringLiteral("Formula"), editor);
    formulaLabel->setStyleSheet(QStringLiteral("font-weight: bold;"));
    formulaEditorLayout->addWidget(formulaLabel);
    formulaEditorLayout->addWidget(m_dynamicFormula, 1);
    formulaRow->addWidget(formulaEditor, 1);
    editorLayout->addLayout(formulaRow, 1);

    auto *actionRow = new QHBoxLayout;
    auto *debugButton = new QPushButton(QStringLiteral("Debug Formula"), editor);
    auto *fixButton = new QPushButton(QStringLiteral("Fix Common Issues"), editor);
    auto *removeButton = new QPushButton(QStringLiteral("Remove Selected Property"), editor);
    actionRow->addWidget(debugButton);
    actionRow->addWidget(fixButton);
    actionRow->addStretch();
    actionRow->addWidget(removeButton);
    editorLayout->addLayout(actionRow);

    m_dynamicValidationLabel = new QLabel(editor);
    m_dynamicValidationLabel->setStyleSheet(QStringLiteral("color: #b00020;"));
    editorLayout->addWidget(m_dynamicValidationLabel);
    m_dynamicDebugOutput = new QLabel(editor);
    m_dynamicDebugOutput->setWordWrap(true);
    m_dynamicDebugOutput->setMinimumHeight(64);
    m_dynamicDebugOutput->setStyleSheet(
        QStringLiteral("background: #f4f4f4; border: 1px solid #d4d4d4; padding: 5px;"));
    editorLayout->addWidget(m_dynamicDebugOutput);
    contentRow->addWidget(editor, 8);
    pageLayout->addLayout(contentRow, 1);

    m_dynamicProperties.append({QString(), TankalaOutputType::Any, QString()});
    m_dynamicPropertyList->addItem(QStringLiteral("1. Dynamic Property"));
    m_dynamicPropertyCount->setValue(1);
    m_dynamicPropertyList->setCurrentRow(0);
    updateRadixBaseCount(ui->radixCountSpinBox->value());

    connect(m_dynamicPropertyCount, qOverload<int>(&QSpinBox::valueChanged),
            this, &StandardNumberSystemWidget::updateDynamicPropertyCount);
    connect(addProperty, &QPushButton::clicked, this, [this] {
        m_dynamicPropertyCount->setValue(m_dynamicPropertyCount->value() + 1);
    });
    connect(m_dynamicPropertyList, &QListWidget::currentRowChanged,
            this, &StandardNumberSystemWidget::selectDynamicProperty);
    connect(m_dynamicPropertyName, &QLineEdit::textChanged,
            this, &StandardNumberSystemWidget::saveDynamicPropertyEditor);
    connect(m_dynamicOutputType, &QComboBox::currentTextChanged,
            this, &StandardNumberSystemWidget::saveDynamicPropertyEditor);
    connect(m_dynamicFormula, &QPlainTextEdit::textChanged,
            this, &StandardNumberSystemWidget::saveDynamicPropertyEditor);
    connect(debugButton, &QPushButton::clicked,
            this, &StandardNumberSystemWidget::debugDynamicFormula);
    connect(fixButton, &QPushButton::clicked,
            this, &StandardNumberSystemWidget::fixCommonFormulaIssues);
    connect(removeButton, &QPushButton::clicked, this, [this] {
        const int row = m_dynamicPropertyList->currentRow();
        if (row < 0 || m_dynamicProperties.size() <= 1)
            return;
        saveDynamicPropertyEditor();
        m_dynamicProperties.removeAt(row);
        const int nextRow = qMin(row, m_dynamicProperties.size() - 1);
        {
            QSignalBlocker countBlock(m_dynamicPropertyCount);
            m_dynamicPropertyCount->setValue(m_dynamicProperties.size());
        }
        {
            QSignalBlocker listBlock(m_dynamicPropertyList);
            m_dynamicPropertyList->clear();
            for (int i = 0; i < m_dynamicProperties.size(); ++i) {
                const QString name = m_dynamicProperties[i].name.isEmpty()
                                         ? QStringLiteral("Dynamic Property")
                                         : m_dynamicProperties[i].name;
                m_dynamicPropertyList->addItem(QStringLiteral("%1. %2").arg(i + 1).arg(name));
            }
            m_dynamicPropertyList->setCurrentRow(nextRow);
        }
        m_selectedDynamicProperty = nextRow;
        const TankalaDynamicProperty &property = m_dynamicProperties[nextRow];
        {
            QSignalBlocker nameBlock(m_dynamicPropertyName);
            QSignalBlocker typeBlock(m_dynamicOutputType);
            QSignalBlocker formulaBlock(m_dynamicFormula);
            m_dynamicPropertyName->setText(property.name);
            m_dynamicOutputType->setCurrentIndex(int(property.outputType));
            m_dynamicFormula->setPlainText(property.formula);
        }
        validateDynamicProperties();
    });
    connect(ui->spinBox_2, qOverload<int>(&QSpinBox::valueChanged),
            this, &StandardNumberSystemWidget::refreshPropertyBlocks);
    refreshPropertyBlocks();
    selectDynamicProperty(0);

    // Apply the initial activated/deactivated state
    activateAndDeactivateSteps();

    // Default
    ui->listWidget->setCurrentItem(STEP_1.item);
    syncDigitControls();
    onNumberSystemFieldsChanged();      // also runs activateAndDeactivateSteps(): button starts disabled
}

StandardNumberSystemWidget::~StandardNumberSystemWidget()
{
    delete ui;   // also destroys the list widget, which deletes its items
}

void StandardNumberSystemWidget::addMixedRadixStepSpacer()
{
    ui->verticalLayout_3->insertSpacerItem(
        4, new QSpacerItem(20, 12, QSizePolicy::Minimum, QSizePolicy::Fixed));
}

void StandardNumberSystemWidget::activateAndDeactivateSteps()
{
    // Update data
    if(is_functional == false) {
        if(STEP_1.isValid == true){
            STEP_2.isActivated = true;
        } else {
            STEP_2.isActivated = false;
        }
    } else {
        if(STEP_1.isValid == true){
            STEP_2.isActivated = true;
            STEP_3.isActivated = true;
        } else {
            STEP_2.isActivated = false;
            STEP_3.isActivated = false;
        };
    }

    // Update UI with updated data
    for (Step* step : steps) {
        Qt::ItemFlags f = step->item->flags();
        f.setFlag(Qt::ItemIsEnabled, step->isActivated);   // locked = greyed out
        step->item->setFlags(f);
    }

    // The dynamic-properties step only applies to functional objects.
    isValid = STEP_1.isValid && STEP_2.isValid && (!is_functional || STEP_3.isValid);
    ui->pushButton->setEnabled(isValid);
}

void StandardNumberSystemWidget::onFunctionalCheckBoxClicked()
{
    // Update the state FIRST, then use it
    is_functional = ui->checkBox->isChecked();
    STEP_1.isValid = nameIsFree();
    ui->label_4->setVisible(!STEP_1.isValid);

    STEP_3.item->setHidden(!is_functional);
    if (is_functional)
        validateDynamicProperties();
    activateAndDeactivateSteps();
}

void StandardNumberSystemWidget::onListWidgetItemSelectionChange()
{
    QListWidgetItem* selectedItem = ui->listWidget->currentItem();

    if(STEP_1.item == selectedItem) {
        ui->stackedWidget->setCurrentIndex(0);
    } else if(STEP_2.item == selectedItem) {
        ui->stackedWidget->setCurrentIndex(1);
    } else if(STEP_3.item == selectedItem) {
        ui->stackedWidget->setCurrentWidget(m_dynamicPropertiesPage);
    }
}

bool StandardNumberSystemWidget::nameIsFree() const
{
    const QString name = ui->lineEdit->text().trimmed();
    const ObjectType type = is_functional ? ObjectType::FNS : ObjectType::NS;
    return !name.isEmpty() && !ObjectRegistry::instance().exists(type, name);
}

bool StandardNumberSystemWidget::numberSystemFieldsAreValid() const
{
    const bool fractional = ui->checkBox_2->isChecked();
    return NSGenerator::isValid(collectRadixBases(),
                                ui->spinBox_2->value(),
                                fractional ? ui->spinBox_3->value() : 0);
}

void StandardNumberSystemWidget::onNameEnteredInLineEdit()
{
    STEP_1.isValid = nameIsFree();
    ui->label_4->setVisible(!STEP_1.isValid);   // "Invalid Name or An object with the name already exists"
}

void StandardNumberSystemWidget::onNumberSystemFieldsChanged()
{
    STEP_2.isValid = numberSystemFieldsAreValid();
    refreshPropertyBlocks();
    if (is_functional)
        validateDynamicProperties();
    activateAndDeactivateSteps();
}

void StandardNumberSystemWidget::syncDigitControls()
{
    // A point needs at least 2 digits: one before it, one after it
    const int digits = ui->spinBox_2->value();
    const bool canBeFractional = digits >= 2;
    ui->groupBox->setEnabled(canBeFractional);
    if (!canBeFractional && ui->checkBox_2->isChecked())
        ui->checkBox_2->setChecked(false);      // toggled() runs this function once more, harmlessly

    ui->spinBox_3->setRange(1, qMax(1, digits - 1));   // always leaves one digit before the point
    ui->frame_6->setEnabled(ui->checkBox_2->isChecked());
}

void StandardNumberSystemWidget::updateRadixBaseCount(int count)
{
    while (m_radixBaseSpins.size() > count) {
        const int index = m_radixBaseSpins.size() - 1;
        m_radixBaseValues[index] = m_radixBaseSpins[index]->value();
        delete m_radixBaseRows.takeLast();
        m_radixBaseSpins.removeLast();
    }
    while (m_radixBaseValues.size() > count)
        m_radixBaseValues.removeLast();

    while (m_radixBaseValues.size() < count)
        m_radixBaseValues.append(m_radixBaseValues.size() + 2);

    while (m_radixBaseSpins.size() < count) {
        const int index = m_radixBaseSpins.size();
        auto *row = new QWidget(ui->radixBasesContainer);
        auto *rowLayout = new QHBoxLayout(row);
        rowLayout->setContentsMargins(0, 0, 0, 0);
        rowLayout->addWidget(new QLabel(QStringLiteral("Radix Base %1").arg(index + 1), row));
        auto *baseSpin = new QSpinBox(row);
        baseSpin->setObjectName(QStringLiteral("radixBaseSpinBox_%1").arg(index + 1));
        baseSpin->setRange(1, 1000);
        baseSpin->setValue(m_radixBaseValues[index]);
        rowLayout->addWidget(baseSpin);
        rowLayout->addStretch();
        m_radixBasesLayout->addWidget(row);
        m_radixBaseRows.append(row);
        m_radixBaseSpins.append(baseSpin);
        connect(baseSpin, qOverload<int>(&QSpinBox::valueChanged), this,
                [this, index](int value) {
                    if (index < m_radixBaseValues.size())
                        m_radixBaseValues[index] = value;
                    onNumberSystemFieldsChanged();
                });
    }

    onNumberSystemFieldsChanged();
}

void StandardNumberSystemWidget::createObject()
{
    if (is_functional) {
        saveDynamicPropertyEditor();
        validateDynamicProperties();
    }
    activateAndDeactivateSteps();
    if (!isValid)          // the button is disabled then, but never trust only the button
        return;

    if (is_functional) {
        const FNS data = collectFunctionalData();
        FNSData *fns = ObjectRegistry::instance().create<FNSData>(
            data.name, data.bases, data.numOfDigits, data.isFractional,
            data.numOfDigitsAfterPoint, data.dynamicProperties);
        if (!fns) {
            onNameEnteredInLineEdit();
            activateAndDeactivateSteps();
            return;
        }
    } else {
        const NS data = collectData();

        NSData *ns = ObjectRegistry::instance().create<NSData>(
            data.name, data.bases, data.numOfDigits, data.isFractional,
            data.numOfDigitsAfterPoint);
        if (!ns) {
            onNameEnteredInLineEdit();
            activateAndDeactivateSteps();
            return;
        }
    }

    // Post creation: back to a clean form. No signals while clearing, otherwise the
    // "invalid name" warning would flash up for the now-empty name field.
    {
        QSignalBlocker block(ui->lineEdit);
        ui->lineEdit->clear();
    }
    ui->label_4->hide();
    ui->spinBox->setValue(2);
    ui->spinBox_2->setValue(1);
    if (m_isMixedRadix) {
        ui->radixCountSpinBox->setValue(3);
        for (int i = 0; i < m_radixBaseSpins.size(); ++i)
            m_radixBaseSpins[i]->setValue(i + 2);
    }
    ui->checkBox_2->setChecked(false);
    ui->stackedWidget->setCurrentIndex(0);
    ui->listWidget->setCurrentItem(STEP_1.item);
    ui->checkBox->setChecked(false);
    ui->label_4->hide();
    m_dynamicPropertyCount->setValue(1);
    m_dynamicProperties = {{QString(), TankalaOutputType::Any, QString()}};
    {
        QSignalBlocker listBlock(m_dynamicPropertyList);
        m_dynamicPropertyList->clear();
        m_dynamicPropertyList->addItem(QStringLiteral("1. Dynamic Property"));
        m_dynamicPropertyList->setCurrentRow(0);
    }
    m_selectedDynamicProperty = 0;
    {
        QSignalBlocker nameBlock(m_dynamicPropertyName);
        QSignalBlocker typeBlock(m_dynamicOutputType);
        QSignalBlocker formulaBlock(m_dynamicFormula);
        m_dynamicPropertyName->clear();
        m_dynamicOutputType->setCurrentIndex(0);
        m_dynamicFormula->clear();
    }
    STEP_3.isValid = false;
    is_functional = false;
    STEP_3.item->setHidden(true);
    syncDigitControls();

    STEP_1.isValid = false;
    onNumberSystemFieldsChanged();     // recomputes STEP_2 and the button
}

struct NS StandardNumberSystemWidget::collectData()
{
    struct NS data;
    data.name = ui->lineEdit->text().trimmed();
    data.bases = collectRadixBases();
    data.numOfDigits = ui->spinBox_2->value();
    data.isFractional = ui->checkBox_2->isChecked();
    // 0 means "no digits after the point"; the app ignores it then
    data.numOfDigitsAfterPoint = data.isFractional ? ui->spinBox_3->value() : 0;

    return data;
}

FNS StandardNumberSystemWidget::collectFunctionalData() const
{
    FNS data;
    data.name = ui->lineEdit->text().trimmed();
    data.bases = collectRadixBases();
    data.numOfDigits = ui->spinBox_2->value();
    data.isFractional = ui->checkBox_2->isChecked();
    data.numOfDigitsAfterPoint = data.isFractional ? ui->spinBox_3->value() : 0;
    data.dynamicProperties = m_dynamicProperties;
    return data;
}

QList<int> StandardNumberSystemWidget::collectRadixBases() const
{
    if (m_isMixedRadix)
        return m_radixBaseValues;
    return {ui->spinBox->value()};
}

TankalaEnvironment StandardNumberSystemWidget::sampleEnvironment() const
{
    TankalaEnvironment environment;
    const QList<int> digitBases =
        NSGenerator::expandRadices(collectRadixBases(), ui->spinBox_2->value());
    for (int i = 0; i < ui->spinBox_2->value(); ++i) {
        const qlonglong sample = digitBases.value(i) > 1 ? 1 : 0;
        const QString number = QString::number(i + 1);
        environment.setInteger(QStringLiteral("C%1").arg(number), sample);
        environment.setInteger(QStringLiteral("C_%1").arg(number), sample);
        environment.setInteger(QStringLiteral("Digit_%1").arg(number), sample);
        environment.setInteger(QStringLiteral("Digit %1").arg(number), sample);
    }
    return environment;
}

void StandardNumberSystemWidget::updateDynamicPropertyCount(int count)
{
    saveDynamicPropertyEditor();
    while (m_dynamicProperties.size() < count)
        m_dynamicProperties.append({QString(), TankalaOutputType::Any, QString()});
    while (m_dynamicProperties.size() > count)
        m_dynamicProperties.removeLast();

    QSignalBlocker listBlock(m_dynamicPropertyList);
    m_dynamicPropertyList->clear();
    for (int i = 0; i < m_dynamicProperties.size(); ++i) {
        const QString name = m_dynamicProperties[i].name.isEmpty()
                                 ? QStringLiteral("Dynamic Property")
                                 : m_dynamicProperties[i].name;
        m_dynamicPropertyList->addItem(QStringLiteral("%1. %2").arg(i + 1).arg(name));
    }
    m_selectedDynamicProperty = qBound(0, m_selectedDynamicProperty, count - 1);
    m_dynamicPropertyList->setCurrentRow(m_selectedDynamicProperty);
    selectDynamicProperty(m_selectedDynamicProperty);
    validateDynamicProperties();
}

void StandardNumberSystemWidget::selectDynamicProperty(int row)
{
    saveDynamicPropertyEditor();
    if (row < 0 || row >= m_dynamicProperties.size()) {
        m_selectedDynamicProperty = -1;
        return;
    }
    m_selectedDynamicProperty = row;
    const TankalaDynamicProperty &property = m_dynamicProperties[row];
    QSignalBlocker nameBlock(m_dynamicPropertyName);
    QSignalBlocker typeBlock(m_dynamicOutputType);
    QSignalBlocker formulaBlock(m_dynamicFormula);
    m_dynamicPropertyName->setText(property.name);
    m_dynamicOutputType->setCurrentIndex(int(property.outputType));
    m_dynamicFormula->setPlainText(property.formula);
    validateDynamicProperties();
}

void StandardNumberSystemWidget::saveDynamicPropertyEditor()
{
    if (m_selectedDynamicProperty < 0 ||
        m_selectedDynamicProperty >= m_dynamicProperties.size())
        return;
    TankalaDynamicProperty &property = m_dynamicProperties[m_selectedDynamicProperty];
    property.name = m_dynamicPropertyName->text().trimmed();
    property.outputType = tankalaOutputTypeFromName(m_dynamicOutputType->currentText());
    property.formula = m_dynamicFormula->toPlainText();
    QListWidgetItem *item = m_dynamicPropertyList->item(m_selectedDynamicProperty);
    if (item) {
        QSignalBlocker listBlock(m_dynamicPropertyList);
        item->setText(QStringLiteral("%1. %2")
                          .arg(m_selectedDynamicProperty + 1)
                          .arg(property.name.isEmpty() ? QStringLiteral("Dynamic Property")
                                                       : property.name));
    }
    validateDynamicProperties();
}

void StandardNumberSystemWidget::validateDynamicProperties()
{
    bool valid = !m_dynamicProperties.isEmpty();
    QString error;
    QSet<QString> propertyNames;
    const TankalaEnvironment environment = sampleEnvironment();

    for (int i = 0; i < m_dynamicProperties.size(); ++i) {
        const TankalaDynamicProperty &property = m_dynamicProperties[i];
        const QString name = property.name.trimmed();
        if (name.isEmpty()) {
            valid = false;
            if (i == m_selectedDynamicProperty)
                error = QStringLiteral("Dynamic property name is required.");
            continue;
        }
        const QString key = name.toCaseFolded();
        if (propertyNames.contains(key)) {
            valid = false;
            if (i == m_selectedDynamicProperty)
                error = QStringLiteral("Dynamic property names must be unique.");
            continue;
        }
        propertyNames.insert(key);

        QString formulaError;
        if (!TankalaLanguage::validate(property.formula, environment, &formulaError)) {
            valid = false;
            if (i == m_selectedDynamicProperty)
                error = formulaError;
        }
    }

    if (m_selectedDynamicProperty >= 0 && error.isEmpty())
        error = QStringLiteral("Formula is valid.");
    m_dynamicValidationLabel->setText(error);
    m_dynamicValidationLabel->setStyleSheet(error == QStringLiteral("Formula is valid.")
                                                 ? QStringLiteral("color: #24733b;")
                                                 : QStringLiteral("color: #b00020;"));
    STEP_3.isValid = valid;
    if (ui->listWidget->currentItem() == STEP_3.item)
        activateAndDeactivateSteps();
}

void StandardNumberSystemWidget::debugDynamicFormula()
{
    saveDynamicPropertyEditor();
    const TankalaResult result = TankalaLanguage::evaluate(
        m_dynamicFormula->toPlainText(), sampleEnvironment());
    m_dynamicDebugOutput->setText(result.ok
        ? QStringLiteral("Debug output: %1").arg(result.value.toString())
        : QStringLiteral("Error: %1").arg(result.error));
}

void StandardNumberSystemWidget::fixCommonFormulaIssues()
{
    QString formula = m_dynamicFormula->toPlainText().trimmed();
    formula.replace(QChar(0x201C), QLatin1Char('"'));
    formula.replace(QChar(0x201D), QLatin1Char('"'));
    formula.replace(QChar(0x2018), QLatin1Char('\''));
    formula.replace(QChar(0x2019), QLatin1Char('\''));
    formula.replace(QRegularExpression(QStringLiteral("(?<![<>=!])=(?!=)")),
                    QStringLiteral("=="));
    m_dynamicFormula->setPlainText(formula);
    saveDynamicPropertyEditor();
}

void StandardNumberSystemWidget::refreshPropertyBlocks()
{
    if (!m_formulaBlocks || m_formulaBlocks->count() == 0)
        return;
    auto *properties = qobject_cast<QListWidget *>(m_formulaBlocks->widget(0));
    if (!properties)
        return;
    const int currentRow = m_dynamicPropertyList ? m_dynamicPropertyList->currentRow() : -1;
    properties->clear();
    for (int i = 0; i < ui->spinBox_2->value(); ++i)
        properties->addItem(QStringLiteral("C%1").arg(i + 1));
    if (currentRow >= 0)
        m_dynamicPropertyList->setCurrentRow(currentRow);
}

