#ifndef LINENUMBEREDEDIT_H
#define LINENUMBEREDEDIT_H

#include <QPlainTextEdit>
#include <QWidget>
#include <QPaintEvent>

// 主类先完整声明，再定义辅助类
class LineNumberedEdit : public QPlainTextEdit
{
    Q_OBJECT
public:
    explicit LineNumberedEdit(QWidget *parent = nullptr);

    int lineNumberAreaWidth() const;
    void lineNumberAreaPaintEvent(QPaintEvent *event);
    void setLineNumberVisible(bool visible);

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void updateLineNumberAreaWidth(int newBlockCount);
    void updateLineNumberArea(const QRect &rect, int dy);

private:
    class LineNumberArea; // 辅助类前向声明
    LineNumberArea *lineNumberArea;
    bool lineNumberVisible = true;
};

// 行号绘制辅助类（嵌套在主类中，避免前向声明问题）
class LineNumberedEdit::LineNumberArea : public QWidget
{
public:
    explicit LineNumberArea(LineNumberedEdit *editor)
        : QWidget(editor), codeEditor(editor) {}

    QSize sizeHint() const override;
    void paintEvent(QPaintEvent *event) override;

private:
    LineNumberedEdit *codeEditor;
};

#endif // LINENUMBEREDEDIT_H
