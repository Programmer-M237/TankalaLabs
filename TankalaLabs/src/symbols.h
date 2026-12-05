#pragma once

#include <QString>
#include <QStringList>

#include <optional>

extern const QStringList symbol;

std::optional<QString> get_symbol(int index);
