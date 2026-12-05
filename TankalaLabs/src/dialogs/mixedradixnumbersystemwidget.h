#pragma once
#include "standardnumbersystemwidget.h"

class MixedRadixNumberSystemWidget final : public StandardNumberSystemWidget {
    Q_OBJECT
public:
    explicit MixedRadixNumberSystemWidget(QWidget *parent = nullptr)
        : StandardNumberSystemWidget(parent, true)
    {
        addMixedRadixStepSpacer();
    }
};
