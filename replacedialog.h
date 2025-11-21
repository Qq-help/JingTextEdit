#ifndef REPLACEDIALOG_H
#define REPLACEDIALOG_H

#include <QDialog>

namespace Ui {
class ReplaceDialog;
}

class ReplaceDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ReplaceDialog(QWidget *parent = nullptr);
    ~ReplaceDialog();

    QString searchText() const;
    QString targetText() const;
    bool isCaseSensitive() const;
    bool isSearchUp() const;

signals:
    void findNext(const QString &search, bool caseSensitive, bool searchUp);
    void replaceCurrent(const QString &search, const QString &target, bool caseSensitive, bool searchUp);
    void replaceAll(const QString &search, const QString &target, bool caseSensitive, bool searchUp);

private slots:
    void on_btFindNext_clicked();
    void on_btReplace_clicked();
    void on_btReplaceAll_clicked();
    void on_btCancel_clicked();

private:
    Ui::ReplaceDialog *ui;
};

#endif // REPLACEDIALOG_H
