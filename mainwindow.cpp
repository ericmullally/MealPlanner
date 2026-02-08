#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "addingredients.h"
#include "addrecipe.h"
#include "viewrecipe.h"
#include <QHash>
#include <QMessageBox>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QJsonDocument>


QStringList selectedIngredients;

QHash<QString, qint32> activeRecipes;

QList<QString> mealPlanSelectedRecipe;

QString mealPlanFile = "MealPlan.json";

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    calorieGoal = 2100;
    proteinGoal = 190;
    setupGoals();
    /// get the names of the categories in ingredients and recipes.
    /// So we dont accedintaly select them with double click later.
    for(int i = 0; i < ui->inventory_tree->topLevelItemCount(); i++){
        inventoryCategories.append(ui->inventory_tree->topLevelItem(i)->text(0));
    }
    for(int i = 0; i < ui->recipe_tree->topLevelItemCount(); i++){
        recipeCategories.append(ui->recipe_tree->topLevelItem(i)->text(0));
    }

    loadAndCheckMealPlan();
}

MainWindow::~MainWindow()
{
    delete ui;
}

/*
 * TODO: Need to make ingredients searchable or filterable.
 *
 * Convert Inventory units to recipe units and figure out if we have enough of that ingredient for the recipe.
 * If we don't, add that ingredient to the shopping list.
 *
 * Produce a shopping list.
 *
 * When adding calories servings should be adjusted to one week worth.
 *
 *
 * Add g after each colorie and protien detail.
 *
 * need to know if the current meal plan is saved before exiting.
 *
 * Images need to be put inot a resources folder for better portability.
*/

////////////////////////////////////////////////////////////////// Generated //////////////////////////////////////////////////

// Add a new Ingredient
void MainWindow::on_actionInventory_triggered()
{
    addIngredients ingredientWindow;
    ingredientWindow.setModal(true);
    bool finishedEditing = false;
    while(!finishedEditing){
        if(ingredientWindow.exec() == QDialog::Accepted){

            QMessageBox::StandardButton reply = QMessageBox::question(this, "Question",
                                                                      "Finished editing?",
                                                                      QMessageBox::Yes | QMessageBox::No,
                                                                      QMessageBox::No);
            if(reply == QMessageBox::Yes){
                if(ingredientWindow.getIngredient().addToDatabase() == -1){
                    qDebug() << "Failed to add ingredient.";
                }
                load_ingredients();
            }

        }else{
            break;
        }
    }

}

// Add a new recipe
void MainWindow::on_actionRecipe_triggered()
{
    bool finishedEditing = false;
    AddRecipe recipeWindow;
    recipeWindow.setModal(true);
    recipeWindow.show();

    while(!finishedEditing){

        if(recipeWindow.exec() == QDialog::Accepted){
            QMessageBox::StandardButton reply = QMessageBox::question(this, "Question",
                                                                      "Finished editing?",
                                                                      QMessageBox::Yes | QMessageBox::No,
                                                                      QMessageBox::No);
            if(reply  == QMessageBox::Yes){
                // We probably add new ingredients
                load_ingredients();

                int success =  recipeWindow.getRecipe().addToDatabase();
                if(success == -1){
                    QErrorMessage* message = new QErrorMessage(this);
                    message->showMessage("Failed to add recipe to database.");

                    return;
                }
                finishedEditing = true;
            }
        }else{
            break;
        }
    }

}

// Edit an existing Ingredient
void MainWindow::on_editIngredients_triggered()
{
    addIngredients* ingrW = new addIngredients();
    ingrW->setModal(true);
    QList<QString> selectedIngr =  getSelectedIngredients();

    if(selectedIngr.size() > 1){

        error.showMessage("Only one Ingredient may be edited at a time.");
        return;
    }
    if(!selectedIngr.isEmpty()){
        auto optIngredient =  findIngredientByName(selectedIngr[0]);

        if(optIngredient){
            Ingredient ingredient = optIngredient.value();
            ingrW->loadIngredient(ingredient);
        }
    }
    bool finishedEditing = false;

    while(!finishedEditing){

        if(ingrW->exec() == QDialog::Accepted){
            QMessageBox::StandardButton reply = QMessageBox::question(this, "Question",
                                                                      "Finished editing?",
                                                                      QMessageBox::Yes | QMessageBox::No,
                                                                      QMessageBox::No);
            if(reply == QMessageBox::Yes){
                ingrW->getIngredient().updateDatabase();
                load_ingredients();
                finishedEditing = true;
            }

        }else{
            break;
        }
    }
}

// Edit existing Recipe
void MainWindow::on_editRecipes_triggered()
{
    AddRecipe* recipeW = new AddRecipe();
    recipeW->setModal(true);

    QList<QString> selectedRecipes = getSelectedRecipeNamesRecTree();

    if(selectedRecipes.size() > 1){
        error.showMessage("Only one recipe may be edited at a time.");
        return;
    }

    if(!selectedRecipes.isEmpty()){
        auto optRecipe = findRecipeByName(selectedRecipes[0]);

        if(optRecipe){
            Recipe recipe = optRecipe.value();
            recipeW->loadRecipe(recipe);
        }

    }

    bool finishedEditing = false;

    while(!finishedEditing){
        if(recipeW->exec() == QDialog::Accepted){

            QMessageBox::StandardButton reply = QMessageBox::question(this, "Question",
                                                                          "Finished editing?",
                                                                          QMessageBox::Yes | QMessageBox::No,
                                                                          QMessageBox::No);
            if(reply ==QMessageBox::Yes){

                int success = recipeW->getRecipe().updateDatabase();
                if(success == -1){
                    qDebug() << "failed to update Recipe: on_editRecipes_triggered";
                    return;
                }
                finishedEditing = true;
            }
        }else{
            break;
        }
    }



}

// Save the meal plan to json file
void MainWindow::on_meal_plan_save_btn_clicked()
{
    QList<qint32> recipeIds;

    QList<QString> selectedNames;
    for(int i = 0; i < ui->meal_plan_tree->topLevelItemCount(); i++) {
        QTreeWidgetItem *topItem = ui->meal_plan_tree->topLevelItem(i);
        for(int j = 0; j < topItem->childCount(); j++) {
            QTreeWidgetItem *child = topItem->child(j);
            QString name = child->text(0);
            qint32 recipeId = activeRecipes[name];
            recipeIds.append(recipeId);
        }
    }


    QFile file("MealPlan.json");
    if (file.open(QIODevice::WriteOnly)) {

        QJsonObject obj;
        obj["end_date"] = QDate::currentDate().addDays(7).toString("yyyy-MM-dd");

        QJsonArray jsonArray;
        for (const auto& id : recipeIds) {
            jsonArray.append(QJsonValue(id));
        }
        obj["recipes"] = jsonArray;
        file.write(QJsonDocument(obj).toJson());
        file.close();
    }

}

// When an ingredient is checked. search for Recipes that use that ingredient.
void MainWindow::on_inventory_tree_itemChanged(QTreeWidgetItem *item, int column)
{
    if(column == 5){
        if(item->checkState(5) == Qt::Checked){
            selectedIngredients.append(item->text(0));
        }else{
            selectedIngredients.removeOne(item->text(0));
        }
        updateRecipeTreeByIngredients(selectedIngredients);
    }


}

// View the recipe.
void MainWindow::on_recipe_tree_itemDoubleClicked(QTreeWidgetItem *item, int column)
{
    // just suppressing this warning
    [[maybe_unused]]int col = column;

    if(recipeCategories.contains(item->text(0)) ){
        // clicked the category name do nothing.
        return;
    }

    displayRecipe(item);

}

// View the recipe
void MainWindow::on_meal_plan_tree_itemDoubleClicked(QTreeWidgetItem *item, int column)
{
    // just suppressing this warning
    [[maybe_unused]]int col = column;

    if(recipeCategories.contains(item->text(0)) ){
        // clicked the category name do nothing.
        return;
    }

    displayRecipe(item);
}

// Removes the selected Recipes from the current meal plan.
void MainWindow::on_remove_recipe_btn_clicked() {
    QList<QString> recipes = getSelectedRecipeNamesMpTree();
    for (const QString& recName : recipes) {
        auto recipe = findRecipeByName(recName);

        mealPlanSelectedRecipe.removeOne(recName);
        updateGoalProgress(-recipe->getCalories(), -recipe->getProtien());
    }

    // Group remaining recipes by meal type
    QMap<QString, QList<QString>> groupedRecipes;
    for (const QString& recName : mealPlanSelectedRecipe) {
        auto recipe = findRecipeByName(recName);
        if (recipe) {
            groupedRecipes[recipe->getMealType()].append(recName);
        }
    }

    // Update existing categories without removing them
    for (int i = 0; i < ui->meal_plan_tree->topLevelItemCount(); ++i) {
        QTreeWidgetItem* mealTypeItem = ui->meal_plan_tree->topLevelItem(i);
        QString mealType = mealTypeItem->text(0);

        while (mealTypeItem->childCount() > 0) {
            delete mealTypeItem->takeChild(0);
        }

        // Re-add children from groupedRecipes if any
        if (groupedRecipes.contains(mealType)) {
            const QList<QString>& recipeNames = groupedRecipes[mealType];
            for (const QString& recName : recipeNames) {
                QTreeWidgetItem* recipeItem = new QTreeWidgetItem(mealTypeItem);
                recipeItem->setText(0, recName);
                recipeItem->setCheckState(1, Qt::Unchecked);
            }
            groupedRecipes.remove(mealType);
        }

    }



    // Force visual refresh
    ui->meal_plan_tree->viewport()->repaint();
    ui->meal_plan_tree->sortItems(0, Qt::AscendingOrder);
    ui->meal_plan_tree->resizeColumnToContents(0);
}

// Adds the selected Recipes to the current meal plan.
void MainWindow::on_add_recipe_btn_clicked()
{

    QList<QString> recipes = getSelectedRecipeNamesRecTree();

    addRecipeToMealPlan(recipes);
}


// Deletes the selected Recipes from the database.
void MainWindow::on_delete_recipe_btn_clicked()
{
    QList<QString> selectedRecipes = getSelectedRecipeNamesRecTree();
    QList<qint32> recipeIds;
    for(int i = 0; i < selectedRecipes.size(); i++){
        recipeIds.append(activeRecipes[selectedRecipes[i]]);
    }

    QString message = "Do you want to Delete the following recipes?";
    int placeholder = 1;
    for (int i = 1; i <= selectedRecipes.size(); i++) {
        message += "\n" + QString::number(i) + ". %" + QString::number(placeholder++);
    }

    QString formattedMessage = message;
    for (const QString& arg : selectedRecipes) {
        formattedMessage = formattedMessage.arg(arg);
    }

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Question",
                                                              formattedMessage,
                                                              QMessageBox::Yes | QMessageBox::No,
                                                              QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QString queryString = "DELETE FROM Recipes WHERE id IN (";
        QStringList placeholders;
        for (int i = 0; i < recipeIds.size(); ++i) {
            placeholders << QString(":id%1").arg(i);
        }
        queryString += placeholders.join(", ") + ")";


        QSqlDatabase db = QSqlDatabase::database();;

        if(!db.isOpen()){
            qDebug() << "Failed to open DB on_delete_recipe_btn_clicked.";
            return;
        }

        QSqlQuery query = QSqlQuery();
        query.prepare(queryString);
        for (int i = 0; i < recipeIds.size(); ++i) {
            query.bindValue(QString(":id%1").arg(i), recipeIds.at(i));
        }
        if(!query.exec()){
            qDebug() << "Failed to delete Recipe:" << query.lastError().text();
            return;
        }
        qDebug() << "Deleted:" << selectedRecipes;
        updateRecipeTreeByIngredients(getSelectedIngredients());
    }
}

////////////////////////////////////////////////////////////// utilities /////////////////////////////////////////////////////

// Adds or removes recipes based on what ingredients are checked.
void MainWindow::updateRecipeTreeByIngredients(QStringList ingrs){

    // Clear the Recipe tree.
    for(int i =0; i < ui->recipe_tree->topLevelItemCount(); i++){
        QTreeWidgetItem* type = ui->recipe_tree->topLevelItem(i);
        type->takeChildren();
    }

    if(ingrs.empty()){
        return;
    }

    QSqlDatabase db = QSqlDatabase::database();
    if(!db.isOpen()){
        qDebug() << "Failed to open db. updateRecipeTreeByIngredients"<< db.lastError().text();
        return;
    }

    // set string with appropriate number of slots per ingredient selcted.
    QString placeholders;
    for (int i = 0; i < ingrs.size(); ++i) {
        if (i > 0) placeholders += ", ";
        placeholders += ":ing" + QString::number(i);
    }

    QString queryStr = QString(R"(
        SELECT r.*, COUNT(DISTINCT i.name) AS match_count
        FROM Recipes r
        JOIN RecipeIngredients ri ON r.id = ri.recipe_id
        JOIN Ingredients i ON ri.ingredient_id = i.id
        WHERE i.name IN (%1)
        GROUP BY r.id, r.title
        ORDER BY match_count DESC
    )").arg(placeholders);

    QSqlQuery query(db);
    query.prepare(queryStr);
    // bind ingredient names to the query arg making a list
    for (int i = 0; i < ingrs.size(); ++i) {
        query.bindValue(":ing" + QString::number(i), ingrs.at(i));
    }

    if(!query.exec()){
        qDebug() << "Query failed. updateRecipeTreeByIngredients" << query.lastError().text();
        return;
    }

    while(query.next()){
        Recipe* recipe = new Recipe();

        recipe->setCalories(query.value("calories").toInt());
        recipe->setId(query.value("id").toInt());
        recipe->setInstructions(query.value("instructions").toString());
        recipe->setName(query.value("title").toString());
        recipe->setProtien(query.value("protein").toInt());
        recipe->setServings(query.value("servings").toInt());
        recipe->setImageName(query.value("imageName").toString());
        recipe->setMealType(query.value("mealType").toString());

        activeRecipes.insert(recipe->getName(), recipe->getId());
        addRecipesToTbl(recipe);
    }


}

std::optional<Recipe> MainWindow::findRecipeById(qint32 id){

    Recipe recipe;
    QSqlDatabase db = QSqlDatabase::database();
    if(!db.isOpen()){
        qDebug() << "Failed to open db. findRecipeById"<< db.lastError().text();
        return std::nullopt;
    }

    QSqlQuery* recipeQuery = new QSqlQuery(db);
    recipeQuery->prepare(R"(SELECT * FROM Recipes WHERE id = :id)");
    recipeQuery->bindValue(":id", QString::number(id));
    if(!recipeQuery->exec()){
        qDebug() << "Failed to get Recipe. MainWindow::findRecipeById: " << recipeQuery->lastError().text();
        return std::nullopt;
    }

    while(recipeQuery->next()){
        recipe.setCalories(recipeQuery->value("calories").toInt());
        recipe.setId(recipeQuery->value("id").toInt());
        recipe.setInstructions(recipeQuery->value("instructions").toString());
        recipe.setName(recipeQuery->value("title").toString());
        recipe.setProtien(recipeQuery->value("protein").toInt());
        recipe.setServings(recipeQuery->value("servings").toInt());
        recipe.setImageName(recipeQuery->value("imageName").toString());
        recipe.setMealType(recipeQuery->value("mealType").toString());

        // add the ingredients to the recipe
        QList<std::tuple<qint32, double, QString>> ingredientList = loadRecipeIngr(recipe.getId());
        for(std::tuple<qint32, double, QString> ingr: ingredientList){
            recipe.addIngredient(&ingr);
        }

    }

    return recipe;
}

std::optional<Recipe> MainWindow::findRecipeByName(QString name){
    Recipe recipe;

    QSqlDatabase db = QSqlDatabase::database();
    if(!db.isOpen()){
        qDebug() << "Failed to open db. findRecipeByName"<< db.lastError().text();
        return std::nullopt;
    }

    QSqlQuery query(db);
    query.prepare(R"(SELECT * FROM Recipes WHERE title = :n)");
    query.bindValue(":n", name);

    if(!query.exec()){
        qDebug() << "Failed to execute query. findRecipeByName" << query.lastError().text();
        qDebug()<< query.boundValue(0);
        return std::nullopt;
    }
    while(query.next()){
        recipe.setCalories(query.value("calories").toInt());
        recipe.setId(query.value("id").toInt());
        recipe.setInstructions(query.value("instructions").toString());
        recipe.setName(query.value("title").toString());
        recipe.setProtien(query.value("protein").toInt());
        recipe.setServings(query.value("servings").toInt());
        recipe.setImageName(query.value("imageName").toString());
        recipe.setMealType(query.value("mealType").toString());
        QList<std::tuple<qint32, double, QString>> ingredientList = loadRecipeIngr(recipe.getId());
        for(std::tuple<qint32, double, QString> ingr: ingredientList){
            recipe.addIngredient(&ingr);
        }
    }

    return recipe;
}

std::optional<Ingredient> MainWindow::findIngredientByName(QString name){
    Ingredient ingredient;

    QSqlDatabase db = QSqlDatabase::database();
    if(!db.isOpen()){
        qDebug() << "Failed to open db. findRecipeByName"<< db.lastError().text();
        return std::nullopt;
    }

    QSqlQuery query(db);
    query.prepare(R"(SELECT * FROM Ingredients WHERE name = :n)");
    query.bindValue(":n", name);

    if(!query.exec()){
        qDebug() << "Failed to execute query. findIngredientByName" << query.lastError().text();
        qDebug()<< query.boundValue(0);
        return std::nullopt;
    }

    while(query.next()){
        ingredient.setCalories(query.value("calories").toInt());
        ingredient.setId(query.value("id").toInt());
        ingredient.setCategory(query.value("category").toString());
        ingredient.setName(query.value("name").toString());
        ingredient.setProtien(query.value("protein").toInt());
        ingredient.setInventory(query.value("quantity").toInt());
        ingredient.setUnits(query.value("uints").toString());
        ingredient.setServingSize(query.value("servingSize").toDouble());

    }

    return ingredient;
}

// Loads the ingredient table with every ingredient in the databse.
void MainWindow::load_ingredients(){

    QSqlDatabase db = QSqlDatabase::database();
    if(!db.isOpen()){
        qDebug() << "failed to open database. in load ingredients." << db.lastError().text();
        return;
    }

    for(int i = 0; i < ui->inventory_tree->topLevelItemCount(); i++){
        QTreeWidgetItem* categoryItem = ui->inventory_tree->topLevelItem(i);

        QSqlQuery query(db);
        QString category = categoryItem->text(0);
        query.prepare(R"(SELECT * FROM Ingredients WHERE category = :category)");
        query.bindValue(":category", category);
        if(!query.exec()){
            qDebug() << "Failed to get ingredients." << db.lastError().text();
            return;
        }

        // clear the category
        categoryItem->takeChildren();

        while(query.next()){
            Ingredient* ingredient = new Ingredient();
            ingredient->setId(query.value("id").toInt());
            ingredient->setName(query.value("name").toString());
            ingredient->setCalories(query.value("calories").toInt());
            ingredient->setProtien( query.value("protein").toInt());
            ingredient->setInventory(query.value("quantity").toDouble());
            ingredient->setUnits(query.value("uints").toString());
            ingredient->setCategory(query.value("category").toString());
            ingredient->setServingSize(query.value("servingSize").toDouble());
            addIngredientToTbl(ingredient);
        }

    }
}

void MainWindow::addRecipesToTbl(Recipe* recipe){

    // this is the top level or category there should only be one.
    QList recipeTypes = ui->recipe_tree->findItems(recipe->getMealType(), Qt::MatchExactly, 0);

    // add the new recipe as a child of the category.
    QTreeWidgetItem* recipeW = new QTreeWidgetItem(recipeTypes[0]);
    recipeW->setText(0, recipe->getName());
    recipeW->setText(1, QString::number(recipe->getCalories()));
    recipeW->setText(2, QString::number(recipe->getProtien()));
    recipeW->setCheckState(3, Qt::Unchecked);
    recipeTypes[0]->addChild(recipeW);

}

void MainWindow::addIngredientToTbl(Ingredient* ingredient){

    QList ingrCategory = ui->inventory_tree->findItems(ingredient->getCategory(), Qt::MatchExactly, 0);

    QTreeWidgetItem* ingredientItem = new QTreeWidgetItem(ingrCategory[0]);
    ingredientItem->setText(0, ingredient->getName());
    ingredientItem->setText(1, QString::number(ingredient->getCalories()));
    ingredientItem->setText(2, QString::number(ingredient->getProtien()));
    ingredientItem->setText(3, QString::number(ingredient->getInventory()));
    ingredientItem->setText(4, ingredient->getUnits());
    ingredientItem->setCheckState(5, Qt::Unchecked);
}

QList<std::tuple<qint32, double, QString>> MainWindow::loadRecipeIngr(int recipe_id){

    QList<std::tuple<qint32, double, QString>> ingredients;

    QSqlDatabase db = QSqlDatabase::database();
    if(!db.isOpen()){
        qDebug() << "Failed to open db. viewRecipe::loadIngredients"<< db.lastError().text();
        return ingredients;
    }
    QSqlQuery* query = new QSqlQuery(db);
    query->prepare(R"(
    SELECT
        i.id AS ingredient_id,
        i.category as category,
        i.calories as calories,
        i.protein as protein,
        ri.quantity as quantity,
        ri.units as units
    FROM RecipeIngredients ri
    JOIN Ingredients i ON ri.ingredient_id = i.id
    WHERE ri.recipe_id = :id;
    )");
    query->bindValue(":id", QString::number(recipe_id));
    if(!query->exec()){
        qDebug() << "Failed to get Ingredient. viewRecipe::loadIngredients: " << db.lastError().text();
        return ingredients;
    }

    while(query->next()){

        qint32 id = query->value("ingredient_id").toInt();
        double qty = query->value("quantity").toDouble();
        QString units = query->value("units").toString();
        std::tuple<qint32, double, QString> ingr = {id, qty, units};
        ingredients.append(ingr);
    }

    return ingredients;

}

// Returns the checked recipes in the Recipes tree
QList<QString> MainWindow::getSelectedRecipeNamesRecTree() const {
    QList<QString> selectedNames;
    for(int i = 0; i < ui->recipe_tree->topLevelItemCount(); i++) {
        QTreeWidgetItem *topItem = ui->recipe_tree->topLevelItem(i);
        for(int j = 0; j < topItem->childCount(); j++) {
            QTreeWidgetItem *child = topItem->child(j);
            if(child->checkState(3) == Qt::Checked) {
                QString id = child->text(0);
                selectedNames.append(id);
            }
        }
    }
    return selectedNames;
}

// Returns the checked recipes in the Meal plan tree
QList<QString> MainWindow::getSelectedRecipeNamesMpTree() const {
    QList<QString> selectedNames;
    for(int i = 0; i < ui->meal_plan_tree->topLevelItemCount(); i++) {
        QTreeWidgetItem *topItem = ui->meal_plan_tree->topLevelItem(i);
        for(int j = 0; j < topItem->childCount(); j++) {
            QTreeWidgetItem *child = topItem->child(j);
            if(child->checkState(1) == Qt::Checked) {
                QString name = child->text(0);
                selectedNames.append(name);
            }
        }
    }
    return selectedNames;
}

// Returns the checked recipes in the Ingredients tree
QList<QString> MainWindow::getSelectedIngredients() const {
    QList<QString> selectedNames;
    for(int i = 0; i < ui->inventory_tree->topLevelItemCount(); i++) {
        QTreeWidgetItem *topItem = ui->inventory_tree->topLevelItem(i);
        for(int j = 0; j < topItem->childCount(); j++) {
            QTreeWidgetItem *child = topItem->child(j);
            if(child->checkState(5) == Qt::Checked) {
                QString name = child->text(0);
                selectedNames.append(name);
            }
        }
    }
    return selectedNames;
}

void MainWindow::displayRecipe(QTreeWidgetItem *item){

    auto optRecipe = findRecipeById(activeRecipes[item->text(0)]);

    if(optRecipe){
        Recipe recipe = optRecipe.value();

        viewRecipe* view = new viewRecipe(this);
        view->loadRecipe(recipe);
        view->setModal(true);
        view->show();
        if(view->exec() == QDialog::Accepted){

        }
    }
}

void MainWindow::setupGoals(){
    ui->calorie_progress->setRange(0, qMax(currentCalories, calorieGoal));
    ui->protien_progress->setRange(0, qMax(currentProtein, proteinGoal));
    updateGoalProgress(currentCalories, currentProtein);
}

void MainWindow::addRecipeToMealPlan(QList<QString> recipes){
    for(QString recName : recipes){
        if(mealPlanSelectedRecipe.contains(recName)){
            continue;
        }
        auto recipe = findRecipeByName(recName);
        QList recipeTypes = ui->meal_plan_tree->findItems(recipe->getMealType(), Qt::MatchExactly, 0);

        QTreeWidgetItem* recipeW = new QTreeWidgetItem(recipeTypes[0]);
        recipeW->setText(0, recipe->getName());
        recipeW->setCheckState(1, Qt::Unchecked);
        recipeTypes[0]->addChild(recipeW);
        updateGoalProgress(recipe->getCalories(), recipe->getProtien());
        mealPlanSelectedRecipe.append(recName);
    }
}

/*
 * Updates the total calories and Protein based on selcected Meal Plan recipes.
 *
*/
void MainWindow::updateGoalProgress(qint32 cal, qint32 pro) {

    currentCalories += cal;
    currentProtein += pro;
    // Set the value to current
    ui->calorie_progress->setValue(currentCalories);
    ui->protien_progress->setValue(currentProtein);

    // Optional: Show text like "1500 / 2000 kcal (75%)"
    ui->calorie_progress->setFormat(QString("%1 / %2 kcal").arg(currentCalories).arg(calorieGoal));
    ui->protien_progress->setFormat(QString("%1 / %2 protein").arg(currentProtein).arg(proteinGoal));

    // Change color based on overage
    if (currentCalories > calorieGoal) {
        ui->calorie_progress->setStyleSheet(
            "QProgressBar {"
            "    border: 2px solid grey;"
            "    border-radius: 5px;"
            "    text-align: center;"
            "}"
            "QProgressBar::chunk {"
            "    background-color: #FF0000;"  // Red for over
            "    width: 20px;"  // Optional: Adjust chunk width for striped look if desired
            "}"
            );
    } else {
        ui->calorie_progress->setStyleSheet(
            "QProgressBar {"
            "    border: 2px solid grey;"
            "    border-radius: 5px;"
            "    text-align: center;"
            "}"
            "QProgressBar::chunk {"
            "    background-color: #00FF00;"  // Green for under/at goal
            "    width: 20px;"
            "}"
            );
    }


    // Change color based on overage
    if (currentProtein > proteinGoal) {
        ui->protien_progress->setStyleSheet(
            "QProgressBar {"
            "    border: 2px solid grey;"
            "    border-radius: 5px;"
            "    text-align: center;"
            "}"
            "QProgressBar::chunk {"
            "    background-color: #FF0000;"  // Red for over
            "    width: 20px;"  // Optional: Adjust chunk width for striped look if desired
            "}"
            );
    } else {
        ui->protien_progress->setStyleSheet(
            "QProgressBar {"
            "    border: 2px solid grey;"
            "    border-radius: 5px;"
            "    text-align: center;"
            "}"
            "QProgressBar::chunk {"
            "    background-color: #00FF00;"  // Green for under/at goal
            "    width: 20px;"
            "}"
            );
    }
}

///////////////////////////////////////////////////////////// Persistance //////////////////////////////////////////////////////

void MainWindow::loadAndCheckMealPlan() {
    QFile file(mealPlanFile);

    if (!file.exists()) {
        qDebug() << "No meal plan file found. Starting fresh.";
        return;
    }

    if (file.open(QIODevice::ReadOnly)) {
        QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        file.close();

        if (doc.isObject()) {
            QJsonObject obj = doc.object();
            QDate endDate = QDate::fromString(obj["end_date"].toString(), "yyyy-MM-dd");
            QDate today = QDate::currentDate();

            if (endDate.isValid() && today >= endDate) {
                // Clear the file (overwrite with empty object)
                if (file.open(QIODevice::WriteOnly)) {
                    file.write(QJsonDocument(QJsonObject()).toJson());
                    file.close();
                    qDebug() << "Meal plan cleared after one week.";
                }
            } else {
                // Get each recipe id and add the recipe to the meal plan table. also add the name to the active recipes.
                QJsonArray recipes = obj["recipes"].toArray();
                QList<QString> recipeNames;
                for (const auto& recipe : recipes) {
                    std::optional<Recipe> optRecipe = findRecipeById(recipe.toInt());

                    if(optRecipe){
                        Recipe rec = optRecipe.value();
                        QString name = rec.getName();
                        recipeNames.append(name);
                        activeRecipes.insert(name,  recipe.toInt());
                    }

                }
                addRecipeToMealPlan(recipeNames);
            }
        }
    }
}


