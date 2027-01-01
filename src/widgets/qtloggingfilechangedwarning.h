/*
    SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

    SPDX-License-Identifier: LGPL-2.0-or-later

*/

#pragma once
#include "libkdebugsettings_private_export.h"
#include <KMessageWidget>
class LIBKDEBUGSETTINGS_EXPORT_TEST_EXPORT QtLoggingFileChangedWarning : public KMessageWidget
{
    Q_OBJECT
public:
    explicit QtLoggingFileChangedWarning(QWidget *parent = nullptr);
    ~QtLoggingFileChangedWarning() override;

Q_SIGNALS:
    void reload();
};
