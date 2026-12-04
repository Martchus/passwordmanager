#include "./entryfiltermodel.h"
#include "./entrymodel.h"

#include <cassert>

namespace QtGui {

/*!
 * \class EntryFilterModel
 * \brief The EntryFilterModel class provides a QSortFilterProxyModel specialization for the EntryModel class.
 *
 * \sa http://qt-project.org/doc/qt-5/qsortfilterproxymodel.html
 */

/*!
 * \brief Constructs a new filter entry model.
 */
EntryFilterModel::EntryFilterModel(QObject *parent)
    : QSortFilterProxyModel(parent)
    , m_sourceModel(nullptr)
{
}

bool EntryFilterModel::isNode(const QModelIndex &parent) const
{
    if (!m_sourceModel || !parent.isValid() || parent.model() != this) {
        return false;
    }
    const auto sourceIndex = mapToSource(parent);
    return sourceIndex.isValid() && m_sourceModel->isNode(sourceIndex);
}

void EntryFilterModel::setSourceModel(QAbstractItemModel *sourceModel)
{
    if (!sourceModel) {
        QSortFilterProxyModel::setSourceModel(sourceModel);
        m_sourceModel = nullptr;
        return;
    }

    auto *const entryModel = qobject_cast<EntryModel *>(sourceModel);
    assert(entryModel);
    QSortFilterProxyModel::setSourceModel(sourceModel);
    m_sourceModel = entryModel;
}

void EntryFilterModel::setInsertTypeToNode()
{
    if (m_sourceModel) {
        m_sourceModel->setInsertTypeToNode();
    }
}

void EntryFilterModel::setInsertTypeToAccount()
{
    if (m_sourceModel) {
        m_sourceModel->setInsertTypeToAccount();
    }
}

bool EntryFilterModel::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const
{
    if (!sourceModel()) {
        return false;
    }

    // just use default implementation
    if (QSortFilterProxyModel::filterAcceptsRow(sourceRow, sourceParent)) {
        return true;
    }

    // also accept rows where the direct parent is accepted
    if (sourceParent.isValid() && QSortFilterProxyModel::filterAcceptsRow(sourceParent.row(), sourceParent.parent())) {
        return true;
    }

    // also accept rows which contain accepted childs
    return hasAcceptedChildren(sourceModel()->index(sourceRow, 0, sourceParent));
}

bool EntryFilterModel::hasAcceptedChildren(const QModelIndex &index) const
{
    const auto *const model = sourceModel();
    if (!model) {
        return false;
    }
    for (int i = 0, rowCount = model->rowCount(index); i < rowCount; ++i) {
        if (filterAcceptsRow(i, index)) {
            return true;
        }
    }
    return false;
}

} // namespace QtGui
