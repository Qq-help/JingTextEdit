#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actionAbout_triggered();

    void on_actionFind_triggered();

    void on_actionReplace_triggered();

    void on_actionNew_triggered();

    void on_actionOpen_triggered();

    void on_actionSave_triggered();

    void on_actionSaveAs_triggered();

    void on_actionExit_triggered();

    void on_actionUndo_triggered();

    void on_actionCut_triggered();

    void on_actionCopy_triggered();

    void on_actionPaste_triggered();

    void on_textEdit_textChanged();

    void on_actionRedo_triggered();

    void on_actionSelectAll_triggered();

    void on_textEdit_copyAvailable(bool b);

    void on_textEdit_redoAvailable(bool b);

    void on_textEdit_undoAvailable(bool b);

    void on_actionFontColor_triggered();

    void on_actionFontBackground_triggered();

    void on_actionBackground_triggered();

    void on_actionChangeWrap_triggered();

    void on_actionToolBar_triggered();

    void on_actionStatusBar_triggered();

    void onFindNextReplace(const QString &search, bool caseSensitive, bool searchUp);

    void onReplaceCurrent(const QString &search, const QString &target, bool caseSensitive, bool searchUp);

    void onReplaceAll(const QString &search, const QString &target, bool caseSensitive, bool searchUp);


    void on_actionShowLine_triggered();

private:
    Ui::MainWindow *ui;
    QLabel statusCursorLabel;
    QLabel statusLabel;
    QString currentFilePath;
    bool textChanged =false;
    bool userEditConfirmed();
    QString filePath = "";
    void updateStatusInfo();
    void onFindNext(const QString &text, bool caseSensitive, bool searchUp);
};
#endif // MAINWINDOW_H
