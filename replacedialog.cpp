#include "replacedialog.h"
#include "ui_replacedialog.h"

ReplaceDialog::ReplaceDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ReplaceDialog)
{
    ui->setupUi(this);
    ui->rbDown->setChecked(true);
}

ReplaceDialog::~ReplaceDialog()
{
    delete ui;
}

QString ReplaceDialog::searchText() const
{
    return ui->searchText->text();
}

QString ReplaceDialog::targetText() const
{
    return ui->targetText->text();
}

bool ReplaceDialog::isCaseSensitive() const
{
    return ui->cbCaseSensetive->isChecked();
}

bool ReplaceDialog::isSearchUp() const
{
    return ui->rbUp->isChecked();
}

void ReplaceDialog::on_btFindNext_clicked()
{
    emit findNext(searchText(), isCaseSensitive(), isSearchUp());
}

void ReplaceDialog::on_btReplace_clicked()
{
    emit replaceCurrent(searchText(), targetText(), isCaseSensitive(), isSearchUp());
}

void ReplaceDialog::on_btReplaceAll_clicked()
{
    emit replaceAll(searchText(), targetText(), isCaseSensitive(), isSearchUp());
}

void ReplaceDialog::on_btCancel_clicked()
{
    this->close();
}
