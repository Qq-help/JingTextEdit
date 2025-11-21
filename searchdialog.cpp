#include "searchdialog.h"
#include "ui_searchdialog.h"

SearchDialog::SearchDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SearchDialog)
{
    ui->setupUi(this);
    ui->rbDown->setChecked(true); // 默认向下
}

SearchDialog::~SearchDialog()
{
    delete ui;
}

QString SearchDialog::searchText() const
{
    return ui->searchText->text();
}

bool SearchDialog::isCaseSensitive() const
{
    return ui->cbCaseSensetive->isChecked();
}

bool SearchDialog::isSearchUp() const
{
    return ui->rbUp->isChecked(); // 读取单选按钮状态
}

void SearchDialog::on_btFindNext_clicked()
{
    emit findNext(
        searchText(),
        isCaseSensitive(),
        isSearchUp()
        );
}

void SearchDialog::on_btCancel_clicked()
{
    this->close();
}
