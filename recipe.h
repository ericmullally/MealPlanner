#ifndef RECIPE_H
#define RECIPE_H

#include <QString>
#include <QList>
#include <QSql>
#include <QSqlQuery>
#include <QDebug>
#include <QSqlError>
#include <QErrorMessage>


class Recipe{

public:


    qint32 getId(){return id;}
    void setId(qint32 i){id = i;}

    QString getName(){return  title;}
    void setName(QString tit){title = tit;}

    qint32 getProtien(){return protien;}
    void setProtien(qint32 p){ protien = p;}

    qint32 getCalories(){return calories;}
    void setCalories(qint32 c){calories = c;}

    QString getInstructions(){return instructions;}
    void setInstructions(QString ins){instructions = ins;}

    QString getImageName(){return imageName;}
    void setImageName(QString img){imageName = img;}

    QString getMealType(){return mealType;}
    void setMealType(QString typ){mealType = typ;}

    double getServings(){return servings;}
    void setServings(qint32 serv){servings = serv;}
    // id, recipe qty, units of qty
    // TODO: This should be a map to keep ingredients unique.
    QList<std::tuple<qint32, double, QString>>* getIngredients(){return &ingredients;};
    void addIngredient(std::tuple<qint32, double, QString>* ing){ingredients.push_back(*ing);};
    void removeIngredient(qint32 ingrId);

    int addToDatabase();
    int updateDatabase();

private:
    qint32 id;
    QString title;
    qint32 protien;
    qint32 calories;
    double servings;
    QString instructions;
    QList<std::tuple<qint32, double, QString>> ingredients;
    QString imageName;
    QString mealType;

};


#endif // RECIPE_H
