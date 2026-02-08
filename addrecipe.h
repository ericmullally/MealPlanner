#ifndef ADDRECIPE_H
#define ADDRECIPE_H

#include <QDialog>
#include <optional>
#include "ingredient.h"
#include "recipe.h"


namespace Ui {
class AddRecipe;
}

class AddRecipe : public QDialog
{
    Q_OBJECT

public:
    explicit AddRecipe(QWidget *parent = nullptr);
    Recipe getRecipe(){return recipe;}
    void loadRecipe(Recipe recipe);
    ~AddRecipe();

private slots:
    void on_ingr_add_btn_clicked();
    bool addNewingredient();
    void addIngredientToTbl();
    std::optional<Ingredient> findIngredientByName(QString ingName);
    std::optional<Ingredient> findIngredientById(qint32 id);

    void on_ingr_del_btn_clicked();

private:
    Ui::AddRecipe *ui;
    void accept();
    bool isEdit = false;
    Recipe recipe;
};

#endif // ADDRECIPE_H
