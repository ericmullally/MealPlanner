#include "viewrecipe.h"
#include "ui_viewrecipe.h"
#include <QBitmap>
#include <QSize>
#include <QMessageBox>

viewRecipe::viewRecipe(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::viewRecipe)
{
    ui->setupUi(this);
    ui->ingredient_tbl->verticalHeader()->setVisible(false);
}

viewRecipe::~viewRecipe()
{
    delete ui;
}


void viewRecipe::loadRecipe(Recipe recipe){

    ui->title_edit->setText(recipe.getName());
    ui->recipe_meal_type_combo->setCurrentText(recipe.getMealType());
    ui->instructions_text->setPlainText(recipe.getInstructions());
    ui->calorie_spin->setValue(recipe.getCalories());
    ui->protein_spin->setValue(recipe.getProtien());
    ui->servings_spin->setValue(recipe.getServings());



    for(const auto& [id, amount, units]: *recipe.getIngredients()){
        auto ingr = findIngredientById(id);

        if(!ingr){
            qDebug() << "Failed to find ingredient. ingredient ID: " << id;
            return;
        }

        int row = ui->ingredient_tbl->rowCount();
        ui->ingredient_tbl->setRowCount(row + 1);

        QTableWidgetItem* ingrName = new QTableWidgetItem(ingr->getName());
        ui->ingredient_tbl->setItem(row, 0, ingrName);

        QTableWidgetItem* ingrQuantity = new QTableWidgetItem(QString::number(amount));
        ui->ingredient_tbl->setItem(row, 1, ingrQuantity);


        QTableWidgetItem* ingrUnits= new QTableWidgetItem(units);
        ui->ingredient_tbl->setItem(row, 2, ingrUnits);

    }

    // This is not portable obviously.
    QString imagePath = "/home/eric/Documents/QT_projects/MealPlan/images/" + recipe.getImageName();
    QPixmap image(imagePath);
    if (!image.isNull()) {
        QPixmap scaled = image.scaled(QSize(200, 200), Qt::KeepAspectRatio, Qt::SmoothTransformation);
        ui->img_lbl->setPixmap(scaled);
    }
    ui->img_lbl->setFixedSize(200, 200);
    ui->img_lbl->setAlignment(Qt::AlignCenter);
    ui->img_lbl->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}

std::optional<Ingredient> viewRecipe::findIngredientById(qint32 id){

    Ingredient ingredient;

    QSqlDatabase db = QSqlDatabase::database();
    if(!db.isOpen()){
        qDebug() << "Failed to open db. viewRecipe::findIngredientById"<< db.lastError().text();
        return std::nullopt;
    }
    QSqlQuery* query = new QSqlQuery(db);
    query->prepare(R"(SELECT * FROM Ingredients WHERE id = :id)");
    query->bindValue(":id", QString::number(id));
    if(!query->exec()){
        qDebug() << "Failed to get Ingredient. viewRecipe::findIngredientById: " << db.lastError().text();
        return std::nullopt;
    }

    while(query->next()){
        ingredient.setCalories(query->value("calories").toInt());
        ingredient.setId(query->value("id").toInt());
        ingredient.setName(query->value("name").toString());
        ingredient.setProtien(query->value("protein").toInt());
        ingredient.setCategory(query->value("category").toString());
        ingredient.setInventory(query->value("quantity").toDouble());
        ingredient.setUnits(query->value("uints").toString());
        ingredient.setServingSize(query->value("servingSize").toDouble());
    }

    return ingredient;
}






















