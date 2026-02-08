#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTreeWidgetItem>
#include "recipe.h"
#include "ingredient.h"
#include <optional>


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
class MealPlan;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);


    void load_ingredients();
    ~MainWindow();

private slots:
    ///////////////////////////////////////////////////////////////////////////// Generated
    void on_remove_recipe_btn_clicked();

    void on_actionInventory_triggered();

    void on_actionRecipe_triggered();

    void on_inventory_tree_itemChanged(QTreeWidgetItem *item, int column);

    void on_editIngredients_triggered();

    void on_editRecipes_triggered();

    void on_add_recipe_btn_clicked();

    void on_meal_plan_tree_itemDoubleClicked(QTreeWidgetItem *item, int column);

    void on_recipe_tree_itemDoubleClicked(QTreeWidgetItem *item, int column);

    void on_delete_recipe_btn_clicked();

    void on_meal_plan_save_btn_clicked();

    //////////////////////////////////////////////////////////////////////////////// Recipe
    void updateRecipeTreeByIngredients(QStringList ingrs);

    void addRecipesToTbl(Recipe* recipe);

    std::optional<Recipe> findRecipeByName(QString name);

    std::optional<Recipe> findRecipeById(qint32 id);

    QList<std::tuple<qint32, double, QString>> loadRecipeIngr(int recipe_id);

    void displayRecipe(QTreeWidgetItem *item);

    QList<QString> getSelectedRecipeNamesRecTree() const;

    QList<QString> getSelectedRecipeNamesMpTree() const;
    /////////////////////////////////////////////////////////////////////////////////Ingreient

    void addIngredientToTbl(Ingredient* ingredient);

    std::optional<Ingredient> findIngredientByName(QString name);

    QList<QString> getSelectedIngredients() const;
    /////////////////////////////////////////////////////////////////////////////////// MealPlan

    void setupGoals();

    void updateGoalProgress(qint32 cal, qint32 pro);

    void addRecipeToMealPlan(QList<QString> recipes);

    void loadAndCheckMealPlan();

private:
    QList<QString> recipeCategories;
    QList<QString> inventoryCategories;
    QErrorMessage error;
    qint32 calorieGoal;
    qint32 proteinGoal;
    qint32 currentCalories = 0;
    qint32 currentProtein = 0;

    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
