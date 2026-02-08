#ifndef VIEWRECIPE_H
#define VIEWRECIPE_H

#include <QDialog>
#include "recipe.h"
#include <optional>
#include "ingredient.h"


namespace Ui {
class viewRecipe;
}

class viewRecipe : public QDialog
{
    Q_OBJECT

public:
    explicit viewRecipe(QWidget *parent = nullptr);


    QString getTitle();
    void setTitle(QString ttl);

    QString getMealType();
    void setMealtype(QString mealT);

    QString getInstructions();
    void setInstructions(QString ins);

    QList<std::tuple<qint32, double, QString>> getIngredients();
    void  setIngredients(QList<std::tuple<qint32, double, QString>> ing);

    qint32 getCalories();
    void  setCalories(qint32 cal);

    qint32 getProtein();
    void setProtein(qint32 pro);

    void loadRecipe(Recipe recipe);

    std::optional<Ingredient> findIngredientById(qint32 id);


    ~viewRecipe();

private:
    Ui::viewRecipe *ui;
};

#endif // VIEWRECIPE_H
