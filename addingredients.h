#ifndef ADDINGREDIENTS_H
#define ADDINGREDIENTS_H

#include <QDialog>
#include <QErrorMessage>
#include <QSql>
#include <QSqlQuery>
#include <QDebug>
#include <QSqlError>
#include "ingredient.h"

namespace Ui {
class addIngredients;
}

class addIngredients : public QDialog
{
    Q_OBJECT

public:
    explicit addIngredients(QWidget *parent = nullptr);

    QString getIngrName();
    QString getIngrCategory();
    qint32 getIngrCalories();
    qint32 getIngrProtien();
    double getInventory();
    QString getUnits();
    double getServingSize();

    void loadIngredient(Ingredient ingr);
    Ingredient getIngredient(){return ingredient;}
    ~addIngredients();

private:
    Ui::addIngredients *ui;
    Ingredient ingredient;
    void accept();
};

#endif // ADDINGREDIENTS_H
