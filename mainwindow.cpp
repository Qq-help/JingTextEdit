#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "aboutdialog.h"
#include "searchdialog.h"
#include "replacedialog.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QColorDialog>
#include <QFontDialog>
#include <QTextCursor>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    statusLabel.setMaximumWidth(150);
    statusLabel.setText("length:"+QString::number(0)+"    lines:"+QString::number(1));
    ui->statusbar->addPermanentWidget(&statusLabel);

    statusCursorLabel.setMaximumWidth(150);
    statusCursorLabel.setText("Ln:"+QString::number(0)+"    Col:"+QString::number(1));
    ui->statusbar->addPermanentWidget(&statusCursorLabel);

    QLabel *author=new QLabel(ui->statusbar);
    author->setText(tr("邱晶晶"));
    ui->statusbar->addPermanentWidget(author);

    ui->actionUndo->setEnabled(false);
    ui->actionRedo->setEnabled(false);
    ui->actionCut->setEnabled(false);
    ui->actionCopy->setEnabled(false);


    ui->toolBar->setVisible(true);
    ui->statusbar->setVisible(true);
    ui->actionToolBar->setChecked(true);
    ui->actionStatusBar->setChecked(true);

    connect(ui->textEdit, &QPlainTextEdit::textChanged, this, &MainWindow::updateStatusInfo);
    connect(ui->textEdit, &QPlainTextEdit::cursorPositionChanged, this, &MainWindow::updateStatusInfo);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionAbout_triggered()
{
    AboutDialog dlg;
    dlg.exec();
}


void MainWindow::on_actionFind_triggered()
{
    SearchDialog *dlg = new SearchDialog(this);
    connect(dlg, &SearchDialog::findNext, this, &MainWindow::onFindNext);
    dlg->show();
}

void MainWindow::onFindNext(const QString &text, bool caseSensitive, bool searchUp)
{
    if (text.isEmpty()) return;

    QTextDocument *doc = ui->textEdit->document();
    QTextCursor cursor = ui->textEdit->textCursor();
    QTextDocument::FindFlags flags;


    if (caseSensitive) flags |= QTextDocument::FindCaseSensitively;
    if (searchUp) flags |= QTextDocument::FindBackward;

    cursor = doc->find(text, cursor, flags);
    bool found = !cursor.isNull();

    if (!found) {
        cursor.setPosition(searchUp ? doc->characterCount() : 0);
        cursor = doc->find(text, cursor, flags);
        found = !cursor.isNull();
        if (!found) {
            QMessageBox::information(this, "提示", "未找到匹配内容");
        }
    }

    if (found) {
        ui->textEdit->setTextCursor(cursor);
    }
}

void MainWindow::on_actionReplace_triggered()
{
    ReplaceDialog *dlg = new ReplaceDialog(this);
    connect(dlg, &ReplaceDialog::findNext, this, &MainWindow::onFindNextReplace);
    connect(dlg, &ReplaceDialog::replaceCurrent, this, &MainWindow::onReplaceCurrent);
    connect(dlg, &ReplaceDialog::replaceAll, this, &MainWindow::onReplaceAll);
    dlg->show();
}

void MainWindow::onFindNextReplace(const QString &search, bool caseSensitive, bool searchUp)
{
    // 复用查找逻辑（与“查找下一个”逻辑一致）
    if (search.isEmpty()) return;
    QTextDocument *doc = ui->textEdit->document();
    QTextCursor cursor = ui->textEdit->textCursor();
    QTextDocument::FindFlags flags;
    if (caseSensitive) flags |= QTextDocument::FindCaseSensitively;
    if (searchUp) flags |= QTextDocument::FindBackward;
    cursor = doc->find(search, cursor, flags);
    bool found = !cursor.isNull();
    if (!found) {
        cursor.setPosition(searchUp ? 0 : doc->characterCount());
        cursor = doc->find(search, cursor, flags);
        found = !cursor.isNull();
        if (!found) {
            QMessageBox::information(this, "提示", "未找到匹配内容");
            return;
        }
    }
    ui->textEdit->setTextCursor(cursor);
    ui->textEdit->ensureCursorVisible();
}

void MainWindow::onReplaceCurrent(const QString &search, const QString &target, bool caseSensitive, bool searchUp)
{
    if (search.isEmpty()) return;
    QTextDocument *doc = ui->textEdit->document();
    QTextCursor cursor = ui->textEdit->textCursor();
    QTextDocument::FindFlags flags;
    if (caseSensitive) flags |= QTextDocument::FindCaseSensitively;
    if (searchUp) flags |= QTextDocument::FindBackward;

    // 1. 确认当前是否有选中的匹配项
    if (cursor.hasSelection() && cursor.selectedText() == search) {
        cursor.insertText(target); // 替换当前选中内容
        // 2. 替换后自动查找下一处
        cursor = doc->find(search, cursor, flags);
        if (!cursor.isNull()) {
            ui->textEdit->setTextCursor(cursor);
            ui->textEdit->ensureCursorVisible();
        } else {
            QMessageBox::information(this, "提示", "已替换当前项，无更多匹配内容");
        }
    } else {
        // 若当前无选中项，先查找再替换
        onFindNextReplace(search, caseSensitive, searchUp);
    }
}

void MainWindow::onReplaceAll(const QString &search, const QString &target, bool caseSensitive, bool searchUp)
{
    if (search.isEmpty()) return;
    QTextDocument *doc = ui->textEdit->document();
    QTextCursor cursor = ui->textEdit->textCursor();
    QTextDocument::FindFlags flags;
    if (caseSensitive) flags |= QTextDocument::FindCaseSensitively;
    if (searchUp) flags |= QTextDocument::FindBackward;

    int count = 0;
    cursor.setPosition(0); // 从文档开头开始
    while (!cursor.isNull()) {
        cursor = doc->find(search, cursor, flags);
        if (!cursor.isNull()) {
            cursor.insertText(target);
            count++;
        }
    }
    QMessageBox::information(this, "提示", QString("共替换 %1 处").arg(count));
}


void MainWindow::on_actionNew_triggered()
{
    if (!userEditConfirmed()) return; // 未确认则终止操作

    ui->textEdit->clear();
    filePath = "";
    textChanged = false;
    this->setWindowTitle("新建文本文件 - 大金文本编辑器");
}


void MainWindow::on_actionOpen_triggered()
{
    if (!userEditConfirmed()) return; // 未确认则终止操作

    QString newFilePath = QFileDialog::getOpenFileName(this, "打开文件", "", "文本文件 (*.txt);;所有文件 (*.*)");
    if (newFilePath.isEmpty()) return;

    QFile file(newFilePath);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        ui->textEdit->setPlainText(in.readAll());
        file.close();
        filePath = newFilePath;
        textChanged = false;
        this->setWindowTitle(QFileInfo(newFilePath).fileName() + " - 大金文本编辑器");
    } else {
        QMessageBox::critical(this, "错误", "无法打开文件：" + file.errorString());
    }
}

void MainWindow::on_actionSave_triggered()
{
    if (filePath.isEmpty()) {
        on_actionSaveAs_triggered();
        return;
    }

    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << ui->textEdit->toPlainText();
        file.close();
        textChanged = false;
        this->setWindowTitle(QFileInfo(filePath).fileName() + " - 大金文本编辑器");
    } else {
        QMessageBox::critical(this, "错误", "无法保存文件：" + file.errorString());
    }
}


void MainWindow::on_actionSaveAs_triggered()
{
    QString newFilePath = QFileDialog::getSaveFileName(this, "另存为", "", "文本文件 (*.txt);;所有文件 (*.*)");
    if (newFilePath.isEmpty()) return;

    if (!newFilePath.endsWith(".txt", Qt::CaseInsensitive)) {
        newFilePath += ".txt";
    }

    QFile file(newFilePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << ui->textEdit->toPlainText();
        file.close();
        filePath = newFilePath;
        textChanged = false;
        this->setWindowTitle(QFileInfo(newFilePath).fileName() + " - 大金文本编辑器");
    } else {
        QMessageBox::critical(this, "错误", "无法保存文件：" + file.errorString());
    }
}
void MainWindow::on_actionExit_triggered()
{
    if (userEditConfirmed()) {
        close();
    }
}


void MainWindow::on_actionUndo_triggered()
{
    ui->textEdit->undo();
}

void MainWindow::on_actionRedo_triggered()
{
    ui->textEdit->redo();
}


void MainWindow::on_actionCut_triggered()
{
    ui->textEdit->cut();
    ui->actionPaste->setEnabled(true);
}


void MainWindow::on_actionCopy_triggered()
{
    ui->textEdit->copy();
    ui->actionPaste->setEnabled(true);
}


void MainWindow::on_actionPaste_triggered()
{
    ui->textEdit->paste();
}


void MainWindow::on_actionSelectAll_triggered()
{
    ui->textEdit->selectAll();
}


void MainWindow::on_textEdit_textChanged()
{
    if (!textChanged) {
        this->setWindowTitle("*" + this->windowTitle());
        textChanged = true;
    }
}
bool MainWindow::userEditConfirmed()
{
    if (textChanged) {
        QString path = (filePath != "") ? filePath : "无标题.txt";
        QMessageBox msg(this);
        msg.setIcon(QMessageBox::Question);
        msg.setWindowTitle("提示");
        msg.setText(QString("是否保存更改 ?").arg(path));
        msg.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);

        int ret = msg.exec();
        switch (ret) {
        case QMessageBox::Yes:
            on_actionSave_triggered();
            break;
        case QMessageBox::No:
            textChanged = false;
            break;
        case QMessageBox::Cancel:
            return false;
        }
    }
    return true;
}



void MainWindow::on_textEdit_copyAvailable(bool b)
{
    ui->actionCopy->setEnabled(b);
    ui->actionCut->setEnabled(b);
}


void MainWindow::on_textEdit_redoAvailable(bool b)
{
    ui->actionRedo->setEnabled(b);
}


void MainWindow::on_textEdit_undoAvailable(bool b)
{
    ui->actionUndo->setEnabled(b);
}


// 设置字体颜色（选中文字）
void MainWindow::on_actionFontColor_triggered()
{
    // 获取当前选中区域的格式（作为初始值）
    QTextCursor cursor = ui->textEdit->textCursor();
    QTextCharFormat format = cursor.charFormat();
    QColor currentColor = format.foreground().color();

    // 弹出颜色选择对话框
    QColor color = QColorDialog::getColor(currentColor, this, "选择字体颜色");
    if (color.isValid()) {
        format.setForeground(QBrush(color));  // 设置前景色（文字颜色）
        cursor.setCharFormat(format);         // 应用格式到选中区域
        ui->textEdit->setTextCursor(cursor);  // 更新光标
    }
}

// 设置字体背景色（选中文字）
void MainWindow::on_actionFontBackground_triggered()
{
    QTextCursor cursor = ui->textEdit->textCursor();
    QTextCharFormat format = cursor.charFormat();
    QColor currentColor = format.background().color();

    QColor color = QColorDialog::getColor(currentColor, this, "选择文字背景色");
    if (color.isValid()) {
        format.setBackground(QBrush(color));  // 设置背景色
        cursor.setCharFormat(format);
        ui->textEdit->setTextCursor(cursor);
    }
}

// 设置文本编辑区背景色
void MainWindow::on_actionBackground_triggered()
{
    // 获取当前背景色
    QPalette palette = ui->textEdit->palette();
    QColor currentColor = palette.color(QPalette::Base);

    QColor color = QColorDialog::getColor(currentColor, this, "选择编辑区背景色");

    if (color.isValid()) {
        palette.setColor(QPalette::Base, color);
        ui->textEdit->setPalette(palette);
    }
}

void MainWindow::on_actionChangeWrap_triggered()
{

    QPlainTextEdit::LineWrapMode currentMode = ui->textEdit->lineWrapMode();

    QPlainTextEdit::LineWrapMode newMode = (currentMode == QPlainTextEdit::WidgetWidth)
                                               ? QPlainTextEdit::NoWrap
                                               : QPlainTextEdit::WidgetWidth;

    ui->textEdit->setLineWrapMode(newMode);


    ui->actionChangeWrap->setChecked(newMode == QPlainTextEdit::WidgetWidth);
}

void MainWindow::on_actionToolBar_triggered()
{
    bool isVisible = ui->toolBar->isVisible();
    ui->toolBar->setVisible(!isVisible);
    ui->actionToolBar->setChecked(!isVisible);
}


void MainWindow::on_actionStatusBar_triggered()
{
    bool isVisible = ui->statusbar->isVisible();
    ui->statusbar->setVisible(!isVisible);
    ui->actionStatusBar->setChecked(!isVisible);
}


void MainWindow::updateStatusInfo()
{

    QString text = ui->textEdit->toPlainText();
    int textLength = text.length();
    int lineCount = ui->textEdit->document()->lineCount();
    statusLabel.setText(QString("length:%1    lines:%2").arg(textLength).arg(lineCount));


    QTextCursor cursor = ui->textEdit->textCursor();
    int currentLine = cursor.blockNumber() + 1;
    int currentCol = cursor.columnNumber() + 1;
    statusCursorLabel.setText(QString("Ln:%1    Col:%2").arg(currentLine).arg(currentCol));
}


void MainWindow::on_actionShowLine_triggered()
{
    // 假设文本编辑框已通过“提升”替换为 LineNumberedEdit
    LineNumberedEdit *edit = qobject_cast<LineNumberedEdit*>(ui->textEdit);
    if (edit) {
        bool visible = !edit->property("lineNumberVisible").toBool();
        edit->setLineNumberVisible(visible);
        edit->setProperty("lineNumberVisible", visible);
        ui->actionShowLine->setChecked(visible); // 同步按钮选中状态
    }
}
