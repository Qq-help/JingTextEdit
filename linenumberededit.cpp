#include "linenumberededit.h"
#include <QPainter>
#include <QTextBlock>
#include <QFontMetrics>

LineNumberedEdit::LineNumberedEdit(QWidget *parent)
    : QPlainTextEdit(parent)
{
    lineNumberArea = new LineNumberArea(this);
    lineNumberVisible = true;

    connect(this, &LineNumberedEdit::blockCountChanged,
            this, &LineNumberedEdit::updateLineNumberAreaWidth);
    connect(this, &LineNumberedEdit::updateRequest,
            this, &LineNumberedEdit::updateLineNumberArea);
    connect(this, &LineNumberedEdit::cursorPositionChanged,
            this, &LineNumberedEdit::ensureCursorVisible);

    updateLineNumberAreaWidth(0);
}

int LineNumberedEdit::lineNumberAreaWidth() const
{
    if (!lineNumberVisible) return 0;

    int digits = 1;
    int maxLine = qMax(1, blockCount());
    while (maxLine >= 10) {
        maxLine /= 10;
        ++digits;
    }
    int space = 3 + fontMetrics().horizontalAdvance(QLatin1Char('9')) * digits;
    return space;
}

void LineNumberedEdit::lineNumberAreaPaintEvent(QPaintEvent *event)
{
    if (!lineNumberVisible) return;

    QPainter painter(lineNumberArea);
    painter.fillRect(event->rect(), QColor(245, 245, 245));

    QTextBlock block = firstVisibleBlock();
    int blockNumber = block.blockNumber();
    int top = qRound(blockBoundingGeometry(block).translated(contentOffset()).top());
    int bottom = top + qRound(blockBoundingRect(block).height());

    while (block.isValid() && top <= event->rect().bottom()) {
        if (block.isVisible() && bottom >= event->rect().top()) {
            QString lineNumText = QString::number(blockNumber + 1);
            painter.setPen(QColor(102, 102, 102));
            painter.drawText(0, top, lineNumberArea->width(), fontMetrics().height(),
                             Qt::AlignRight | Qt::AlignVCenter, lineNumText);
        }

        block = block.next();
        top = bottom;
        bottom = top + qRound(blockBoundingRect(block).height());
        ++blockNumber;
    }
}
void LineNumberedEdit::resizeEvent(QResizeEvent *event)
{
    QPlainTextEdit::resizeEvent(event);

    QRect contentRect = contentsRect();
    lineNumberArea->setGeometry(QRect(contentRect.left(), contentRect.top(),
                                      lineNumberAreaWidth(), contentRect.height()));
}

void LineNumberedEdit::updateLineNumberAreaWidth(int /* newBlockCount */)
{
    setViewportMargins(lineNumberAreaWidth(), 0, 0, 0);
}

void LineNumberedEdit::updateLineNumberArea(const QRect &rect, int dy)
{
    if (dy != 0) {
        lineNumberArea->scroll(0, dy);
    } else {
        lineNumberArea->update(0, rect.y(), lineNumberArea->width(), rect.height());
    }

    if (rect.contains(viewport()->rect())) {
        updateLineNumberAreaWidth(0);
    }
}

void LineNumberedEdit::setLineNumberVisible(bool visible)
{
    lineNumberVisible = visible;
    updateLineNumberAreaWidth(0);
    lineNumberArea->update();
}

QSize LineNumberedEdit::LineNumberArea::sizeHint() const
{
    return QSize(codeEditor->lineNumberAreaWidth(), 0);
}

void LineNumberedEdit::LineNumberArea::paintEvent(QPaintEvent *event)
{
    codeEditor->lineNumberAreaPaintEvent(event);
}
