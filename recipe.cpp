#include "recipe.h"


int Recipe::addToDatabase(){

    QSqlDatabase db = QSqlDatabase::database();
    if(!db.isOpen()){
        qDebug() << "Failed to open db."<< db.lastError().text();
        return -1;
    }

    QSqlQuery query(db);
    query.prepare(R"(
        INSERT INTO Recipes (title, calories, protein, servings, instructions, imageName, mealType)
        VALUES (:title, :calories, :protein, :servings, :instructions, :imageName, :mealType)
    )");

    query.bindValue(":title", getName());
    query.bindValue(":calories", getCalories());
    query.bindValue(":protein", getProtien());
    query.bindValue(":servings", getServings());
    query.bindValue(":instructions", getInstructions());
    query.bindValue(":imageName", getImageName());
    query.bindValue(":mealType", getMealType());

    if (!query.exec()) {
        qDebug() << "Error inserting Recipe:" << query.lastError().text();
        return -1;
    }
    int recipe_id = query.lastInsertId().toInt();

    if(recipe_id == -1){
        qDebug() << "Failed to retrieve recipe_id:" << query.lastError().text();
        return -1;
    }

    for(auto&& [ingr_id, quantity, units] : *getIngredients()){

        QSqlQuery query(db);
        query.prepare(R"(
        INSERT INTO RecipeIngredients (recipe_id,  ingredient_id, quantity, units)
        VALUES (:recipe_id, :ingredient_id, :quantity, :units)
            )");

        query.bindValue(":recipe_id", recipe_id);
        query.bindValue(":ingredient_id", ingr_id);
        query.bindValue(":quantity", quantity);
        query.bindValue(":units", units);
        if (!query.exec()) {
            qDebug() << "Error inserting addToDatabase->recipeIngredients:" << query.lastError().text();
            return -1;
        }
    }

    qDebug() << "Added " << getName() << " to database." ;
    return recipe_id;

}

int Recipe::updateDatabase(){

    QSqlDatabase db = QSqlDatabase::database();
    if(!db.isOpen()){
        qDebug() << "Failed to open db."<< db.lastError().text();
        return -1;
    }

    QSqlQuery query(db);
    query.prepare(R"(
    UPDATE Recipes
    SET title = :title, calories = :calories, protein = :protein, servings = :servings,
        instructions = :instructions, imageName = :imageName, mealType = :mealType
    WHERE id = :id
    )");

    query.bindValue(":id", getId());
    query.bindValue(":title", getName());
    query.bindValue(":calories", getCalories());
    query.bindValue(":protein", getProtien());
    query.bindValue(":servings", getServings());
    query.bindValue(":instructions", getInstructions());
    query.bindValue(":imageName", getImageName());
    query.bindValue(":mealType", getMealType());

    if (!query.exec()) {
        qDebug() << "Error Updating Recipe:" << query.lastError().text();

        return -1;
    }


    QSqlQuery deleteQuery(db);
    deleteQuery.prepare("DELETE FROM RecipeIngredients WHERE recipe_id = :recipe_id");
    deleteQuery.bindValue(":recipe_id", QString::number(getId()));

    if (!deleteQuery.exec()) {
        qDebug() << "Error deleting from RecipeIngredients:" << deleteQuery.lastError().text();

        return -1;
    }


    for(auto&& [ingr_id, quantity, units] : *getIngredients()) {

        QSqlQuery insertQuery(db);
        insertQuery.prepare(R"(
        INSERT INTO RecipeIngredients (recipe_id, ingredient_id, quantity, units)
        VALUES (:recipe_id, :ingredient_id, :quantity, :units)
        )");
        insertQuery.bindValue(":recipe_id", QString::number(getId()));
        insertQuery.bindValue(":ingredient_id", QString::number(ingr_id));
        insertQuery.bindValue(":quantity", QString::number(quantity));
        insertQuery.bindValue(":units", units);

        if (!insertQuery.exec()) {
            qDebug() << "Error inserting into RecipeIngredients: ID: " << ingr_id << "DB Error: " << insertQuery.lastError().text();

            return -1;
        }
    }

    qDebug() << "Updated " << getName() << " in database." ;

    return getId();

}

void Recipe::removeIngredient(qint32 ingrId){
    for (auto it = ingredients.begin(); it != ingredients.end(); ++it) {
        if (std::get<0>(*it) == ingrId) {
            ingredients.erase(it);
            return;
        }
    }
}
