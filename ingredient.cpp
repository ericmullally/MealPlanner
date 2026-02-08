#ifndef INGREDIENT_CPP
#define INGREDIENT_CPP

#include "ingredient.h"



int Ingredient::addToDatabase(){
    QSqlDatabase db = QSqlDatabase::database();
    if(!db.isOpen()){
        qDebug() << "Failed to open db."<< db.lastError().text();
        return -1;
    }

    QSqlQuery query(db);
    query.prepare(R"(
        INSERT INTO Ingredients (category, name, calories, protein, quantity, uints, servingSize)
        VALUES (:category, :name, :calories, :protein, :quantity, :uints, :servingSize)
    )");

    query.bindValue(":category", getCategory());
    query.bindValue(":name", getName());
    query.bindValue(":calories", getCalories());
    query.bindValue(":protein", getProtien());
    query.bindValue(":quantity", getInventory());
    query.bindValue(":uints", getUnits());
    query.bindValue(":servingSize", getServingSize());

    if (!query.exec()) {
        qDebug() << "Error inserting ingredient:" << query.lastError().text();
        return -1;
    }

    int ingrId = query.lastInsertId().toInt();
    if(ingrId == -1){
        qDebug() << "Error Retrieving Id:" << query.lastError().text();
    }

    return ingrId;
}

int Ingredient::updateDatabase(){
    QSqlDatabase db = QSqlDatabase::database();
    if(!db.isOpen()){
        qDebug() << "Failed to open db."<< db.lastError().text();
        return -1;
    }

    QSqlQuery query(db);
    query.prepare(R"(
    UPDATE Ingredients
    SET category = :category, name = :name, calories = :calories, protein = :protein,
        quantity = :quantity, uints = :uints, servingSize = :servingSize
    WHERE id = :id
    )");

    query.bindValue(":id", getId());
    query.bindValue(":category", getCategory());
    query.bindValue(":name", getName());
    query.bindValue(":calories", getCalories());
    query.bindValue(":protein", getProtien());
    query.bindValue(":quantity", getInventory());
    query.bindValue(":uints", getUnits());
    query.bindValue(":servingSize", getServingSize());

    if (!query.exec()) {
        qDebug() << "Error Updating Ingredient:" << query.lastError().text();
        return -1;
    }

    return 0;
}

#endif // INGREDIENT_CPP


