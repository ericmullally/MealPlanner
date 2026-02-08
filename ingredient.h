#ifndef INGREDIENT_H
#define INGREDIENT_H

#include <QString>
#include <QList>
#include <QSql>
#include <QSqlQuery>
#include <QDebug>
#include <QSqlError>
#include <QErrorMessage>


class Ingredient{

public:
    qint32 getId(){return id;}
    void setId(qint32 i){id = i;}

    QString getCategory(){return category;};
    void setCategory(QString cat){category = cat;};

    QString getName(){return name;};
    void setName(QString nam){name = nam;};

    qint32 getCalories(){return calories;};
    void setCalories(qint32 cal){calories = cal; };

    qint32 getProtien(){return protien;};
    void setProtien(qint32 pro){protien = pro;};

    double getInventory(){return inventory;};
    void setInventory(double inv){inventory = inv;};

    QString getUnits(){return units;};
    void setUnits(QString uni){units = uni;};

    double getServingSize(){return servingSize;};
    void setServingSize(double size){servingSize = size;};

    int addToDatabase();
    int updateDatabase();


private:
    qint32 id;
    QString category;
    QString name;
    qint32 calories;
    qint32 protien;
    double inventory;
    QString units;
    double servingSize;

};


#endif // INGREDIENT_H
