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

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QCheckBox>
#include <QFileSystemWatcher>
#include <QGraphicsProxyWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QImage>
#include <QLabel>
#include <QList>
#include <QMainWindow>
#include <QPushButton>
#include <QSlider>
#include <QToolButton>

#include "dclutdockwidget.h"
#include "drcspage.h"
#include "loadformats.h"
#include "mainwidget.h"
#include "pagecomposelinksdockwidget.h"
#include "pageenhancementsdockwidget.h"
#include "pageoptionsdockwidget.h"
#include "palettedockwidget.h"
#include "saveformats.h"
#include "x26dockwidget.h"

class QAction;
class QMenu;
class TeletextWidget;

class MainWindow : public QMainWindow
{
	Q_OBJECT

public:
	MainWindow();
	explicit MainWindow(const QString &fileName);

	void tile(const QMainWindow *previous);

protected:
	void closeEvent(QCloseEvent *event) override;

private slots:
	void newFile();
	void open();
	bool save();
	bool saveAs();
	void reload();
	void exportAuto();
	void exportFile(bool fromAuto);
	void exportZXNet();
	void exportEditTF();
	void exportImage();
	void exportM29();
	void updateRecentFileActions();
	void clearRecentFiles();
	void updateExportAutoAction();
	void updateMarginAction();
	void openRecentFile();
	void about();
	void updatePageWidgets();
	void updateCursorPosition();

#ifndef QT_NO_CLIPBOARD
	void imageToClipboard();
#endif // !QT_NO_CLIPBOARD
	void insertRow(bool copyRow);
	void deleteRow();
	void insertSubPage(bool afterCurrentSubPage, bool copyCurrentSubPage);
	void deleteSubPage();

	void setSceneDimensions();
	void setBorder(int newViewBorder);
	void setAspectRatio(int newViewAspectRatio);
	void setSmoothTransform(bool smoothTransform);
	void zoomIn();
	void zoomOut();
	void zoomSet(int viewZoom);
	void zoomReset();

	void loadDRCSFile(int drcsType, QString fileName = "");
	void clearDRCSFile(int drcsType);
	void swapDRCS();

	void updateWatchedFile(const QString &path);

	void toggleInsertMode();

private:
	enum { m_MaxRecentFiles = 10 };
	const float aspectRatioHorizontalScaling[4] = { 0.6, 0.6, 0.8, 0.5 };

	void init();
	void createActions();
	void createStatusBar();
	void writeSettings();
	bool maybeSave();
	void openFile(const QString &fileName);
	void loadFile(const QString &fileName);
	void extractImages(QImage sceneImage[], bool smooth = false, bool flashExtract = false);
	void prependToRecentFiles(const QString &fileName);
	bool saveFile(const QString &fileName);
	void setCurrentFile(const QString &fileName);
	static QString strippedName(const QString &fullFileName);
	MainWindow *findMainWindow(const QString &fileName) const;

	TeletextWidget *m_textWidget;
	LevelOneScene *m_textScene;
	QGraphicsView *m_textView;

	QList<DRCSPage> m_drcsPage[2];
	QString m_drcsFileName[2];
	QFileSystemWatcher m_fileWatcher;

	int m_viewBorder, m_viewAspectRatio, m_viewZoom;
	bool m_viewSmoothTransform;
	PageOptionsDockWidget *m_pageOptionsDockWidget;
	PageEnhancementsDockWidget *m_pageEnhancementsDockWidget;
	X26DockWidget *m_x26DockWidget;
	PaletteDockWidget *m_paletteDockWidget;
	PageComposeLinksDockWidget *m_pageComposeLinksDockWidget;
	DClutDockWidget *m_dClutDockWidget;

	QAction *m_recentFileActs[m_MaxRecentFiles];
	QAction *m_recentFileSubMenuAct;
	QAction *m_exportAutoAct;
	QAction *m_marginAct;
	QAction *m_deleteSubPageAction;
	QAction *m_rowZeroAct;
	QAction *m_borderActs[3];
	QAction *m_aspectRatioActs[4];
	QAction *m_revealAct;
	QAction *m_renderModeActs[4];
	QAction *m_smoothTransformAction;
	QAction *m_drcsSection[2], *m_drcsClear[2], *m_drcsSwap;

	QAction *m_gridAct;
	QAction *m_showControlCodesAct;

	QLabel *m_subPageLabel, *m_cursorPositionLabel;
	QToolButton *m_previousSubPageButton, *m_nextSubPageButton;
	QSlider *m_zoomSlider;
	QPushButton *m_insertModePushButton;
	QRadioButton *m_levelRadioButton[4];

	QString m_curFile, m_exportAutoFileName, m_exportImageFileName;
	bool m_isUntitled, m_reExportWarning;

	LoadFormats m_loadFormats;
	SaveFormats m_saveFormats;
};

#endif
