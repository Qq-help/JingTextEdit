#ifndef SEARCHDIALOG_H
#define SEARCHDIALOG_H

#include <QDialog>

namespace Ui {
class SearchDialog;
}

class SearchDialog : public QDialog
{
    Q_OBJECT
public:
    explicit SearchDialog(QWidget *parent = nullptr);
    ~SearchDialog();

    QString searchText() const;
    bool isCaseSensitive() const;
    bool isSearchUp() const; // true为向上，false为向下

signals:
    void findNext(const QString &text, bool caseSensitive, bool searchUp);

private slots:
    void on_btFindNext_clicked();
    void on_btCancel_clicked();

private:
    Ui::SearchDialog *ui;
};
#endif // SEARCHDIALOG_H
