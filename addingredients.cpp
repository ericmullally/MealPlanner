#include "addingredients.h"
#include "ui_addingredients.h"

addIngredients::addIngredients(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::addIngredients)
{
    ui->setupUi(this);
}


QString addIngredients::getIngrName(){
    return ui->name_text->text();
}

QString addIngredients::getIngrCategory(){
    return ui->category_box->currentText();
}

qint32 addIngredients::getIngrCalories(){
    return ui->calories_spin->value();
}

qint32 addIngredients::getIngrProtien(){
    return ui->protien_spin->value();
}

double addIngredients::getInventory(){
    return ui->quantity_spin->value();
}

QString addIngredients::getUnits(){
    return ui->units_combo->currentText();
}

double addIngredients::getServingSize(){
    return ui->serving_size_spin->value();
}

void addIngredients::accept(){
    if(ui->name_text->text().isEmpty()||
        ui->category_box->currentIndex() == -1 ||
        ui->units_combo->currentIndex() == -1){
        QErrorMessage* message = new QErrorMessage(this);
        message->showMessage("Please check fields. Name, Category, and units.");
        return;
    }

    ingredient.setName(ui->name_text->text());
    ingredient.setCalories(ui->calories_spin->value());
    ingredient.setCategory(ui->category_box->currentText());
    ingredient.setProtien(ui->protien_spin->value());
    ingredient.setServingSize(ui->serving_size_spin->value());
    ingredient.setUnits(ui->units_combo->currentText());
    ingredient.setInventory(ui->quantity_spin->value());


    QDialog::accept();
}

void addIngredients::loadIngredient(Ingredient ingr){
    ingredient = ingr;

    ui->name_text->setText(ingredient.getName());
    ui->calories_spin->setValue(ingredient.getCalories());
    ui->protien_spin->setValue(ingredient.getProtien());
    ui->quantity_spin->setValue(ingredient.getInventory());
    ui->serving_size_spin->setValue(ingredient.getServingSize());
    ui->category_box->setCurrentText(ingredient.getCategory());
    ui->units_combo->setCurrentText(ingredient.getUnits());
}

addIngredients::~addIngredients()
{
    delete ui;
}
