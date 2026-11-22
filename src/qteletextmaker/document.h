/*
 * Copyright (C) 2020-2026 Gavin MacGregor
 *
 * This file is part of QTeletextMaker.
 *
 * QTeletextMaker is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * QTeletextMaker is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with QTeletextMaker.  If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <QAbstractListModel>
#include <QList>
#include <QObject>
#include <QUndoStack>
#include <QVariant>

#include "levelonepage.h"

class ClutModel : public QAbstractListModel
{
	Q_OBJECT

public:
	ClutModel(QObject *parent = 0);

	int rowCount(const QModelIndex &parent = QModelIndex()) const override;
	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
	void setSubPage(LevelOnePage *page);

private:
	LevelOnePage *m_subPage;
};

class TeletextDocument : public QObject
{
	Q_OBJECT

public:
	TeletextDocument();
	~TeletextDocument();

	bool isEmpty() const;
	void clear();

	int numberOfSubPages() const;
	LevelOnePage* subPage(int p) const;
	LevelOnePage* currentSubPage() const;
	int currentSubPageIndex() const;
	void selectSubPageIndex(int newSubPageIndex, bool refresh=false);
	void selectSubPageNext();
	void selectSubPagePrevious();
	void insertSubPage(int beforeSubPageIndex, bool copySubPage);
	void deleteSubPage(int subPageToDelete);
	void deleteSubPageToRecycle(int subPageToRecycle);
	void unDeleteSubPageFromRecycle(int subPage);
	void loadFromList(QList<PageBase> const &subPageList);
	void loadMetaData(QVariantHash const &metadata);
	int pageNumber() const;
	void setPageNumber(int pageNumber);
	void setPageNumberFromString(QString pageNumberString);
	QString description() const;
	void setDescription(QString newDescription);
	void setFastTextLinkPageNumberOnAllSubPages(int linkNumber, int pageNumber);
	QUndoStack* undoStack() const;
	ClutModel* clutModel() const;
	int cursorRow() const;
	int cursorColumn() const;
	void cursorUp(bool shiftKey=false);
	void cursorDown(bool shiftKey=false);
	void cursorLeft(bool shiftKey=false);
	void cursorRight(bool shiftKey=false);
	void moveCursor(int cursorRow, int cursorColumn, bool selectionInProgress=false);
	bool rowZeroAllowed() const;
	void setRowZeroAllowed(bool allowed);
	int selectionTopRow() const;
	int selectionBottomRow() const;
	int selectionLeftColumn() const;
	int selectionRightColumn() const;
	int selectionWidth() const;
	int selectionHeight() const;
	bool selectionActive() const;
	int selectionCornerRow() const;
	int selectionCornerColumn() const;
	void setSelectionCorner(int row, int column);
	void setSelection(int topRow, int leftColumn, int bottomRow, int rightColumn);
	void cancelSelection();
	void setMarginsToSelection();
	void setMargins(int topRow, int leftColumn, int bottomRow, int rightColumn);
	void clearMargins();
	void moveCursorIntoMargins();
	int marginTopRow() const;
	int marginBottomRow() const;
	int marginLeftColumn() const;
	int marginRightColumn() const;
	int marginWidth() const;
	int marginHeight() const;
	bool marginActive() const;
	bool previousMarginAvail() const;
	int levelRequired() const;

signals:
	void cursorMoved();
	void selectionMoved();
	void marginChanged();
	void colourChanged(int i);
	void dClutChanged(bool g, int m, int i);
	void pageOptionsChanged();
	void aboutToChangeSubPage();
	void subPageSelected();
	void contentsChanged();

	void tripletCommandHighlight(int tripletNumber);

private:
	QString m_description;
	int m_pageNumber, m_currentSubPageIndex;
	QList<LevelOnePage *> m_subPages;
	QList<LevelOnePage *> m_recycleSubPages;
	QUndoStack *m_undoStack;
	int m_cursorRow, m_cursorColumn, m_selectionCornerRow, m_selectionCornerColumn;
	int m_marginTop, m_marginBottom, m_marginLeft, m_marginRight;
	bool m_marginActive;
	int m_prevMarginTop, m_prevMarginBottom, m_prevMarginLeft, m_prevMarginRight;
	bool m_prevMargin;
	bool m_rowZeroAllowed;
	LevelOnePage *m_selectionSubPage;
	ClutModel *m_clutModel;
};

#endif
