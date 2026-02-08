#include "addrecipe.h"
#include "ui_addrecipe.h"
#include "addingredients.h"

#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlError>

AddRecipe::AddRecipe(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AddRecipe)
{
    ui->setupUi(this);
    ui->ingredient_tbl->verticalHeader()->setVisible(false);
}

AddRecipe::~AddRecipe()
{
    delete ui;
}

void AddRecipe::on_ingr_add_btn_clicked()
{

    if(ui->ingr_name_edit->text().isEmpty()||
        ui->ingr_quantity_spin->value() < 0     ||
        ui->ingr_units_combo->currentIndex() == -1){
        QErrorMessage* message = new QErrorMessage(this);
        message->showMessage("Please check fields. Name, Quanity and Units.");
        return;
    }

    // try to find the ingredient in the database
    auto dbIngredient = findIngredientByName(ui->ingr_name_edit->text());

    // Create a new ingredient
    if(!dbIngredient.has_value()){
        QErrorMessage* message = new QErrorMessage(this);
        message->setModal(true);
        message->showMessage("Ingredients not found. It must be added to the database.");
        if(message->exec() == QDialog::Accepted){
            if(!addNewingredient()){
                QErrorMessage* message = new QErrorMessage(this);
                message->setModal(true);
                message->showMessage("Failed to add new Ingredient.");
                return;
            }
        }else{
            QErrorMessage* message = new QErrorMessage(this);
            message->setModal(true);
            message->showMessage("Ingredient creation abandoned.");
            return;
        }

    }else{


        std::tuple<qint32, double, QString> tblIngr = {dbIngredient->getId(),  ui->ingr_quantity_spin->value(), ui->ingr_units_combo->currentText()};
        recipe.addIngredient(&tblIngr);
        addIngredientToTbl();
    }


}

void AddRecipe::on_ingr_del_btn_clicked()
{

    for(int i =0; i < ui->ingredient_tbl->rowCount(); i++){
        QTableWidgetItem* item = ui->ingredient_tbl->item(i, 3);
        if (item && item->checkState() == Qt::Checked) {
            const QString name = ui->ingredient_tbl->item(i, 0)->text();
            auto ingr = findIngredientByName(name);
            recipe.removeIngredient(ingr->getId());
            ui->ingredient_tbl->removeRow(i);
        }
    }

}

void AddRecipe::addIngredientToTbl(){

    // Inregdient table columns Name, Quantity, Units, Select. ex: sugar 1 tbsp. checkbox

    int row = ui->ingredient_tbl->rowCount();
    ui->ingredient_tbl->setRowCount(row + 1);

    QTableWidgetItem* ingrName = new QTableWidgetItem(ui->ingr_name_edit->text());
    ui->ingredient_tbl->setItem(row, 0, ingrName);

    QTableWidgetItem* ingrQuantity = new QTableWidgetItem(QString::number(ui->ingr_quantity_spin->value()));
    ui->ingredient_tbl->setItem(row, 1, ingrQuantity);

    QTableWidgetItem* ingrUnits= new QTableWidgetItem(ui->ingr_units_combo->currentText());
    ui->ingredient_tbl->setItem(row, 2, ingrUnits);

    QTableWidgetItem* selectItem = new QTableWidgetItem();
    selectItem->setFlags(selectItem->flags() | Qt::ItemIsUserCheckable | Qt::ItemIsEnabled);
    selectItem->setCheckState(Qt::Unchecked);
    ui->ingredient_tbl->setItem(row, 3, selectItem);

    // clear fields after added.
    ui->ingr_name_edit->setText("");
    ui->ingr_quantity_spin->setValue(0);
    ui->ingr_units_combo->setCurrentIndex(-1);

}

std::optional<Ingredient> AddRecipe::findIngredientByName(QString ingName){

    Ingredient ingredient;

    QSqlDatabase db = QSqlDatabase::database();
    if(!db.isOpen()){
        qDebug() << "Failed to open db."<< db.lastError().text();
        return std::nullopt;
    }

    QSqlQuery query(db);
    query.prepare("SELECT * FROM Ingredients WHERE LOWER(name) LIKE :search");
    query.bindValue(":search", "%" + ingName + "%");

    if(!query.exec()){
        qDebug()<< "Query failed." << db.lastError().text();
    }

    if(query.next()){
        ingredient.setId(query.value("id").toInt());
        ingredient.setName(query.value("name").toString());
        ingredient.setCalories(query.value("calories").toInt());
        ingredient.setProtien(query.value("protein").toInt());
        ingredient.setServingSize(query.value("servingSize").toDouble());
        ingredient.setInventory(query.value("quantity").toDouble());
        ingredient.setCategory(query.value("category").toString());
        return ingredient;
    }

    return std::nullopt;
}

std::optional<Ingredient> AddRecipe::findIngredientById(qint32 id){

    Ingredient ingredient;

    QSqlDatabase db = QSqlDatabase::database();
    if(!db.isOpen()){
        qDebug() << "Failed to open db. AddRecipe::findIngredientById"<< db.lastError().text();
        return std::nullopt;
    }
    QSqlQuery* query = new QSqlQuery(db);
    query->prepare(R"(SELECT * FROM Ingredients WHERE id = :id)");
    query->bindValue(":id", QString::number(id));
    if(!query->exec()){
        qDebug() << "Failed to get Ingredient. AddRecipe::findIngredientById: " << db.lastError().text();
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

bool AddRecipe::addNewingredient(){

    addIngredients ingredientWindow;
    if(ingredientWindow.exec() == QDialog::Accepted){
        Ingredient ingredient;
        ingredient.setName(ingredientWindow.getIngrName());
        ingredient.setCalories(ingredientWindow.getIngrCalories());
        ingredient.setCategory(ingredientWindow.getIngrCategory());
        ingredient.setProtien(ingredientWindow.getIngrProtien());
        ingredient.setServingSize(ingredientWindow.getServingSize());
        ingredient.setUnits(ingredientWindow.getUnits());
        ingredient.setInventory(ingredientWindow.getInventory());
        int ingrId  = ingredient.addToDatabase();
        if(ingrId != -1){
            std::tuple<qint32, double, QString> tblIngr = {ingrId, ui->ingr_quantity_spin->value(), ui->ingr_units_combo->currentText()};
            recipe.addIngredient(&tblIngr);
        }else{
            qDebug() << "Failed to add ingredient to recipe.";
            return false;
        }
        addIngredientToTbl();
        return true;
    }
    return false;
}

void AddRecipe::loadRecipe(Recipe rec){
    isEdit = true;
    recipe = rec;
    ui->recipe_title_edit->setText(recipe.getName());
    ui->recipe_meal_type_combo->setCurrentText(recipe.getMealType());
    ui->recipe_instructions_text_3->setPlainText(recipe.getInstructions());
    ui->recipe_calorie_spin->setValue(recipe.getCalories());
    ui->recipe_protien_spin->setValue(recipe.getProtien());
    ui->recipe_servings_spin->setValue(recipe.getServings());
    ui->recipe_image_text->setText(recipe.getImageName());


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

        QTableWidgetItem* selectItem = new QTableWidgetItem();
        selectItem->setFlags(selectItem->flags() | Qt::ItemIsUserCheckable | Qt::ItemIsEnabled);
        selectItem->setCheckState(Qt::Unchecked);
        ui->ingredient_tbl->setItem(row, 3, selectItem);
    }


}

void AddRecipe::accept(){
    if(ui->recipe_title_edit->text().isEmpty() ||
        ui->recipe_meal_type_combo->currentIndex() == -1){
        QErrorMessage* message = new QErrorMessage(this);
        message->showMessage("Please check fields. Title and Meal Type.");
        return;
    }
    if(ui->ingredient_tbl->rowCount() == 0 ){
        QErrorMessage* message = new QErrorMessage(this);
        message->showMessage("Your ingredients are empty.");
        return;
    }

    recipe.setName(ui->recipe_title_edit->text());
    recipe.setMealType(ui->recipe_meal_type_combo->currentText());
    recipe.setCalories(ui->recipe_calorie_spin->value());
    recipe.setProtien(ui->recipe_protien_spin->value());
    recipe.setInstructions(ui->recipe_instructions_text_3->toPlainText());
    recipe.setImageName(ui->recipe_image_text->text());
    recipe.setServings(ui->recipe_servings_spin->value());

    if(isEdit){
        QList<std::tuple<qint32, double, QString>>* ingrs = recipe.getIngredients();

        for(auto && [id, quantity, units]: *ingrs){
            std::tuple<qint32, double, QString> newIngr = {id, quantity, units};
            recipe.removeIngredient(id);
            recipe.addIngredient(&newIngr);
        }

    }

    QDialog::accept();
}








