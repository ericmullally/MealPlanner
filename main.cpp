#include "mainwindow.h"

#include <QApplication>

#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlError>
#include <QDebug>
#include <QString>

bool setupDatabase(const QString& dbPath);


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    if(!setupDatabase("mealPlan.db")){
        qDebug() << "Failed to create Database.";
    }
    MainWindow w;

    w.load_ingredients();
    w.show();
    return a.exec();
}



// set up the database
bool setupDatabase(const QString& dbPath) {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbPath);


    if (!db.open()) {
        qDebug() << "Error: Failed to open database:" << db.lastError().text();
        return false;
    }

    QSqlQuery pragmaQuery(db);
    if (!pragmaQuery.exec("PRAGMA foreign_keys = ON;")) {
        qDebug() << "Error enabling foreign keys:" << pragmaQuery.lastError().text();
        db.close();
        return false;
    }
///////////////////////////////////////////////////Fix this spelling on next reset
    // Create Ingredients table
    QString createIngredientsTable = R"(
        CREATE TABLE IF NOT EXISTS Ingredients (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            category TEXT NOT NULL,
            name TEXT NOT NULL UNIQUE,
            calories INTEGER NOT NULL,
            protein INTEGER NOT NULL,
            quantity DOUBLE NOT NULL,
            uints TEXT NOT NULL,
            servingSize DOUBLE NOT NULL DEFAULT 0.0
        );
    )";

    // Create Recipes table
    QString createRecipesTable = R"(
        CREATE TABLE IF NOT EXISTS Recipes (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            title TEXT NOT NULL,
            calories INTEGER NOT NULL,
            protein INTEGER NOT NULL,
            servings DOUBLE NOT NULL,
            instructions TEXT,
            imageName TEXT,
            mealType TEXT NOT NULL
        );
    )";

    // Create lookup table for many-to-many relationship
    QString createRecipeIngredientsTable = R"(
        CREATE TABLE IF NOT EXISTS RecipeIngredients (
            recipe_id INTEGER NOT NULL,
            ingredient_id INTEGER NOT NULL,
            quantity DOUBLE NOT NULL,
            units TEXT NOT NULL,
            PRIMARY KEY (recipe_id, ingredient_id),
            FOREIGN KEY (recipe_id) REFERENCES Recipes(id) ON DELETE CASCADE,
            FOREIGN KEY (ingredient_id) REFERENCES Ingredients(id) ON DELETE CASCADE
        );
    )";

    QSqlQuery query(db);

    // Execute create statements
    if (!query.exec(createIngredientsTable)) {
        qDebug() << "Error creating Ingredients table:" << query.lastError().text();
        db.close();
        return false;
    }

    if (!query.exec(createRecipesTable)) {
        qDebug() << "Error creating Recipes table:" << query.lastError().text();
        db.close();
        return false;
    }

    if (!query.exec(createRecipeIngredientsTable)) {
        qDebug() << "Error creating RecipeIngredients table:" << query.lastError().text();
        db.close();
        return false;
    }


    return true;
}
