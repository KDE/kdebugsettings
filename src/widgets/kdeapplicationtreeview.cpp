/*
    SPDX-FileCopyrightText: 2023-2026 Laurent Montel <montel@kde.org>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "kdeapplicationtreeview.h"

#include "kdeapplicationlistviewdelegate.h"
#include "model/kdeapplicationloggingcategorymodel.h"
#include "model/kdeapplicationloggingcategoryproxymodel.h"
#include <QHeaderView>

using namespace Qt::Literals::StringLiterals;
KDEApplicationTreeView::KDEApplicationTreeView(KDEApplicationLoggingCategoryProxyModel *proxyModel, QWidget *parent)
    : QTreeView(parent)
    , mKdeApplicationLoggingCategoryProxyModel(proxyModel)
    , mDelegate(new KDEApplicationListViewDelegate(this))
{
    header()->hide();
    setRootIsDecorated(false);
    setAlternatingRowColors(true);
    setSelectionBehavior(QAbstractItemView::SelectRows);
    setSelectionMode(ExtendedSelection);
    setEditTriggers(AllEditTriggers);
    setUniformRowHeights(true);
}

KDEApplicationTreeView::~KDEApplicationTreeView() = default;

void KDEApplicationTreeView::setLoggingCategoryModel(KDEApplicationLoggingCategoryModel *newLoggingCategoryModel)
{
    mKdeApplicationLoggingCategoryModel = newLoggingCategoryModel;
    mKdeApplicationLoggingCategoryModel->setObjectName("mKdeApplicationLoggingCategoryModel"_L1);

    mKdeApplicationLoggingCategoryProxyModel->setSourceModel(mKdeApplicationLoggingCategoryModel);
    setModel(mKdeApplicationLoggingCategoryProxyModel);
    // Hide column when we have model.
    hideColumn(KDEApplicationLoggingCategoryModel::LoggingTypeRole);
    hideColumn(KDEApplicationLoggingCategoryModel::CategoryRole);
    hideColumn(KDEApplicationLoggingCategoryModel::GeneratedToolTipRole);
    setItemDelegateForColumn(KDEApplicationLoggingCategoryModel::LoggingTypeStrRole, mDelegate);
    resizeColumnToContents(KDEApplicationLoggingCategoryModel::DescriptionRole);
}

void KDEApplicationTreeView::setFilterRuleStr(const QString &str)
{
    mKdeApplicationLoggingCategoryProxyModel->setFilterText(str);
}

void KDEApplicationTreeView::changeCategoryType(LoggingCategory::LoggingType type)
{
    const auto selected = selectedIndexes();
    LoggingCategory::List lst;
    if (selected.isEmpty()) {
        const int total = mKdeApplicationLoggingCategoryProxyModel->rowCount();
        for (int i = 0; i < total; ++i) {
            const QModelIndex index = mKdeApplicationLoggingCategoryProxyModel->mapToSource(
                mKdeApplicationLoggingCategoryProxyModel->index(i, KDEApplicationLoggingCategoryModel::CategoryRole));
            auto cat = index.data().value<LoggingCategory>();
            cat.loggingType = type;
            lst.append(std::move(cat));
        }
    } else {
        for (const auto &indexSelected : selected) {
            if (indexSelected.column() != KDEApplicationLoggingCategoryModel::DescriptionRole) {
                continue;
            }
            const QModelIndex index = mKdeApplicationLoggingCategoryProxyModel->mapToSource(
                mKdeApplicationLoggingCategoryProxyModel->index(indexSelected.row(), KDEApplicationLoggingCategoryModel::CategoryRole));
            auto cat = index.data().value<LoggingCategory>();
            cat.loggingType = type;
            lst.append(std::move(cat));
        }
    }
    if (!lst.isEmpty()) {
        mKdeApplicationLoggingCategoryModel->replaceCategories(lst);
    }
}

void KDEApplicationTreeView::selectAllDebugCategories()
{
    changeCategoryType(LoggingCategory::All);
}

void KDEApplicationTreeView::deSelectAllDebugCategories()
{
    changeCategoryType(LoggingCategory::Info);
}

void KDEApplicationTreeView::deSelectAllMessagesCategories()
{
    changeCategoryType(LoggingCategory::Off);
}

void KDEApplicationTreeView::insertCategories(const LoggingCategory::List &list)
{
    mKdeApplicationLoggingCategoryModel->insertCategories(list);
}

void KDEApplicationTreeView::restoreToDefault()
{
    LoggingCategory::List lst;
    const int total = mKdeApplicationLoggingCategoryProxyModel->rowCount();
    lst.reserve(total);
    for (int i = 0; i < total; ++i) {
        const QModelIndex index = mKdeApplicationLoggingCategoryProxyModel->mapToSource(
            mKdeApplicationLoggingCategoryProxyModel->index(i, KDEApplicationLoggingCategoryModel::CategoryRole));
        auto cat = index.data().value<LoggingCategory>();
        cat.loggingType = cat.defaultSeverityType;
        lst.append(std::move(cat));
    }
    if (!lst.isEmpty()) {
        mKdeApplicationLoggingCategoryModel->replaceCategories(lst);
    }
}

LoggingCategory::List KDEApplicationTreeView::rules(bool forceSavingAllRules) const
{
    return mKdeApplicationLoggingCategoryProxyModel->rules(forceSavingAllRules);
}

#include "moc_kdeapplicationtreeview.cpp"
