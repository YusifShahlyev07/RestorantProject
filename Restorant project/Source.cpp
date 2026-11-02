#include <iostream>
#include "Vector.h"
#include "MyException.h"
#include <iomanip>
#include <fstream>
#include <sstream>
using namespace std;
// prototype
class Ingredient;
class FoodIngredient;
class Food;
class Storage;
class Menu;
class User;
class CartItem;
class Cart;

//Ingredient
class Ingredient {
	string name;
	double total_kq;
	double price;
public:
	Ingredient() {
		this->name = "";
		this->total_kq = 0;
		this->price = 0;
	}
	Ingredient(string name,double kq,double price):Ingredient() {
		setname(name);
		set_total_kq(kq);
		setprice(price);
	};
	void setname(string name) {
		if (name.empty() == false) {
			this->name = name;
			return;
		}
		throw(MyException("invalid name input...",__LINE__));
	}
	void set_total_kq(double kq) {
		if (kq >= 0 && kq < 1000) {
			this->total_kq = kq;
			return;
		}
		throw(MyException("invalid kq input...", __LINE__));
	}

	void add_quantity(double kq) {
		if (kq > 0 && kq < 1000) {
			this->total_kq += kq;
			return;
		}
		throw(MyException("invalid kq input...", __LINE__));
	}


	void setprice(double price) {
		if (price > 0 && price < 100) {
			this->price = price;
			return;
		}
		throw(MyException("invalid price input...", __LINE__));
	}

	string getname() const { return this->name; }
	double get_total_kq() const { return this->total_kq; }
	double getprice() const { return this->price; }

	void Show() const{
		cout << "Name: " << this->getname() << endl;
		cout << "Kq/quantity: " << this->get_total_kq() << endl;
		cout << "Price: " << this->getprice() << endl;
	}
};

//Storage
class Storage {
	MyVector<Ingredient> ingredients;
public:
	Storage() {
		cout << "Storage created" << endl;
	}

	void addIngredientToStorage(string name, double kq, double price) {
		int index = GetIndexByName(name);
		if (index == -1) {
			Ingredient ingredient;
			ingredient.setname(name);
			ingredient.set_total_kq(kq);
			ingredient.setprice(price);
			ingredients.push_back(ingredient);
		}
		else {
			ingredients[index].set_total_kq(ingredients[index].get_total_kq() + kq);
		}
	}

	void changePriceOfIngredient(string name, double price) {
		int index = GetIndexByName(name);
		if (index == -1)
		{
			throw(MyException(name + " is not in storage",__LINE__));
		}
		ingredients[index].setprice(price);
	}

	void IncreaseAmountOfProduct(string name, double kq) {
		int index = GetIndexByName(name);
		if (index == -1) {
			throw(MyException(name + " is not in storage", __LINE__));
		}
		ingredients[index].set_total_kq(ingredients[index].get_total_kq() + kq);
	}

	void DecreaseAmountOfProduct(string name, double kq) {
		int index = GetIndexByName(name);
		if (index == -1) {
			throw(MyException(name + " not in storage", __LINE__));
		}

		if (kq < 0) {
			throw(MyException("Invalid kq", __LINE__));
		}

		double current_kq = ingredients[index].get_total_kq();
		if (current_kq < kq) {
			throw(MyException("Not enough ingredients", __LINE__));
		}
		ingredients[index].set_total_kq(current_kq - kq);
	}

	int GetIndexByName(string name) {
		for (size_t i = 0; i < ingredients.GetSize(); i++)
		{
			if (ingredients[i].getname() == name) {
				return i;
			}
		}
		return -1;
	}

	double get_total_kqByName(string name) {
		for (size_t i = 0; i < ingredients.GetSize(); i++)
		{
			if (ingredients[i].getname() == name) { return ingredients[i].get_total_kq(); }
		}
		return 0;
	}

	void save_ingredients_in_storage(MyVector<Ingredient>& ingredients, string path = "storage.txt") {
		ofstream fs(path, ios::out);
		if (fs.is_open())
			for (size_t i = 0; i < ingredients.GetSize(); i++)
			{
				fs << ingredients[i].getname() << '#' << ingredients[i].get_total_kq() << '#' << ingredients[i].getprice() << '\n';
			}
		else {
			throw(MyException("file couldn't open", __LINE__));
		}
		fs.close();
	}

	void load_ingredints_from_storage(MyVector<Ingredient>& ingredients, string path = "storage.txt") {
		ifstream fs(path);
		if (fs.is_open()) {
			string row;
			while (getline(fs, row)) {
				string name, _kq, _price;

				stringstream ss(row);
				getline(ss, name, '#');
				getline(ss, _kq, '#');
				getline(ss, _price);

				double kq = stod(_kq);
				double price = stod(_price);

				Ingredient ingredient(name, kq, price);
				ingredients.push_back(ingredient);
			}
		}
		else {
			throw(MyException("File couldn't open", __LINE__));
		}
		fs.close();
	}

	MyVector<Ingredient>& get_ingredients() {
		return this->ingredients;
	}

	void Show() {
		for (size_t i = 0; i < ingredients.GetSize(); i++)
		{
			ingredients[i].Show();
			cout << endl;
		}
	}
};

//FoodIngredient - bir basa storageden axtar sonra elave et
class FoodIngredient{
	Storage* storage;
	string name; // storagedeki mehsulun adi
	double quantity; // yemek icinde mehsulun miqdari
public:
	FoodIngredient() {
		this->storage = nullptr;
		this->name = "";
		this->quantity = 0;
	}
	FoodIngredient(Storage*storage,string name,double quantity){
		this->storage = storage;
		setname(name);
		setquantity(quantity);
	}

	void setname(string name) {
		int index = storage->GetIndexByName(name);
		if (index == -1) {
			throw(MyException("invalid name input...", __LINE__));
		}
		this->name = name;
	}

	void setquantity(double quantity) {
		if (quantity > 0) {
			this->quantity = quantity;
			return;
		}
		throw(MyException("invalid quantity input...", __LINE__));
	}

	string getname() const { return this->name; }
	double getquantity() const { return this->quantity; }

	void Show() const{
		cout << "Name: " << this->name << endl;
		cout << "Quantity: " << this->quantity << endl;
	}
};

//Food
class Food {
	MyVector<FoodIngredient> food;
	Storage* storage; // storagenin adresi lazimdir onun methodunu isletmek ucun
	string food_name;
	double food_price;
public:
	Food() {
		this->storage = nullptr;
		this->food_name = "";
		this->food_price = 0;
	}
	Food(Storage* storage,string food_name,double food_price) {
		this->storage = storage;
		setfood_name(food_name);
		setfood_price(food_price);
	};
	void setfood_name(string food_name) {
		if (food_name.length() > 4) {
			this->food_name = food_name;
			return;
		}
		throw(MyException("invalid name input...", __LINE__));
	}

	void setfood_price(double food_price) {
		if (food_price > 0) {
			this->food_price = food_price;
			return;
		}
		throw(MyException("invalid price input...", __LINE__));
	}

	string getfood_name() const { return this->food_name; }
	double getfood_price() const { return this->food_price; }

	void AddIngredientToFood(string ingredient_name, double quantity) {
		int index = storage->GetIndexByName(ingredient_name);
		if (index == -1) {
			throw(MyException("invalid name input...", __LINE__));
		}
		bool ingredient_in_food = false;
		for (size_t i = 0; i < food.GetSize(); i++)
		{
			if (food[i].getname() == ingredient_name) {
				if (quantity > 0) {
					food[i].setquantity(food[i].getquantity() + quantity);
					ingredient_in_food = true;
					return;
				}
				throw(MyException("Invalid quantity", __LINE__));
			}
		}
		if(!ingredient_in_food)
			food.push_back(FoodIngredient(storage,ingredient_name, quantity));
	}

	bool IsValid() {
		if (food.GetSize() == 0)
			return false;
		return true;
	}

	void removeIngredientFromFood(int index) {
		food.pop_index(index);
	}

	int getFoodIngredientIndexByName(string ingredient_name) {
		for (size_t i = 0; i < food.GetSize(); i++)
		{
			if (food[i].getname() == ingredient_name)
				return i;
		}
		return -1;
	}

	FoodIngredient& getFoodIngredient(int index) {
		return food[index];
	}

	void ShowFoodIngredients() {
		for (size_t i = 0; i < food.GetSize(); i++)
		{
			food[i].Show();
		}
	}

	int getIngredientCount() const{
		return food.GetSize();
	}
};

class Menu {
	MyVector<Food> foods;
	Storage* storage;
public:
	Menu(Storage* storage) {
		this->storage = storage;
	}

	void addFoodToMenu(string food_name, double price) {
		for (size_t i = 0; i < foods.GetSize(); i++)
		{
			if (foods[i].getfood_name() == food_name) {
				throw(MyException("This food already in menu", __LINE__));
			};
		}
		Food food(storage, food_name, price); // food yaradildi
		foods.push_back(food);
	}

	void AddIngredientToFood(string food_name,string ingredient_name, double quantity) {
		int index = storage->GetIndexByName(ingredient_name);
		if (index == -1) {
			throw(MyException("invalid name input...", __LINE__));
		}
		int food_index = getFoodIndexByName(food_name);
		if (food_index == -1) {
			throw(MyException("invalid name input...", __LINE__));
		}
		
		foods[food_index].AddIngredientToFood(ingredient_name, quantity);
	}

	void changeFoodPrice(string name, double new_price) {
		int index = getFoodIndexByName(name);
		if (index == -1) {
			throw(MyException("Invalid name", __LINE__));
		}
		foods[index].setfood_price(new_price);
	}

	void changeFoodName(string name, string new_name) {
		int index = getFoodIndexByName(name);
		int n_index = getFoodIndexByName(new_name);
		if (n_index != -1) {
			throw(MyException("New name used already", __LINE__));
		}
		if (index == -1) {
			throw(MyException("Invalid name", __LINE__));
		}
		foods[index].setfood_name(new_name);
	}

	//
	void removeIngredientFromFood(string food_name, string ingredient_name) {
		int index = getFoodIndexByName(food_name);
		if (index == -1) {throw(MyException("Invalid name", __LINE__));}
		int ingredient_index = foods[index].getFoodIngredientIndexByName(ingredient_name);
		if (ingredient_index==-1) { throw(MyException("Invalid ingredient name", __LINE__)); }
		foods[index].removeIngredientFromFood(ingredient_index);
	}

	void removeFood(string food_name) {
		int index = getFoodIndexByName(food_name);
		if (index == -1) { throw MyException("Invalid food name", __LINE__); }
		foods.pop_index(index);
	}

	void ShowMenu() {
		int counter = 0;
		for (size_t i = 0; i < foods.GetSize(); i++) {
			if (foods[i].IsValid()) {
				cout << "Food: "<< foods[i].getfood_name() << endl;
				cout << "Price: "<< foods[i].getfood_price() << endl;

				foods[i].ShowFoodIngredients();

				cout << "-----------------"<<endl;
				counter++;
			}
		}
		if (counter == 0) {
			cout << "Foods will be added soon!" << endl;
			return;
		}
	}

	Food& getFoodByName(string name) {
		int index = getFoodIndexByName(name);
		if (index == -1) { throw MyException("Invalid name", __LINE__); }
		return foods[index];
	}

	int getFoodIndexByName(string name) {
		for (size_t i = 0; i < foods.GetSize(); i++)
		{
			if (foods[i].getfood_name() == name) {
				return i;
			}
		}
		return -1;
	}
};

class User {
	string username;
	string password;
	double balance;

	void setusername(string username) {
		if (username.length() < 6) {
			throw(MyException("Invalid username", __LINE__));
		}
		this->username = username;
	}
public:
	User() {
		username = "";
		password = "";
		balance = 0;
	}
	User(string username, string password) {
		setusername(username);
		setpassword(password);
		this->balance = 0;
	}
	void setpassword(string password) {
		if (password.length() < 6) {
			throw(MyException("Invalid password", __LINE__));
		}
		this->password = password;
	}

	void addBalance(double balance) {
		if (balance > 0) {
			this->balance += balance;
			return;
		}
		throw(MyException("Invalid balance", __LINE__));
	}

	void withdraw(double amount) {
		this->balance -= amount;
	}

	string getusername() const { return this->username; }
	string getpassword() const { return this->password; }
	double getbalance() const { return this->balance; }
};

class CartItem {
	string food_name; // meselen 2 dene pizza
	int quantity;
public:
	CartItem() {
		food_name = "";
		quantity = 0;
	}

	CartItem(string food_name, int quantity) {
		setfood_name(food_name);
		setquantity(quantity);
	}

	void setfood_name(string food_name) {
		if (food_name.length() > 5) {
			this->food_name = food_name;
			return;
		}
		throw(MyException("Invalid food name", __LINE__));
	}

	void setquantity(int quantity) {
		if (quantity > 0) {
			this->quantity = quantity;
			return;
		}
		throw(MyException("Invalid quantity",__LINE__));
	}

	string getfood_name() const { return this->food_name; }
	int getquantity() const { return this->quantity; }
};

class Cart {
	MyVector<CartItem> cart;
	Menu* menu;
public:
	Cart(Menu* menu) {
		this->menu = menu;
	}
	void addCartItem(string food_name, int quantity) {
		int index = menu->getFoodIndexByName(food_name);
		if (index == -1) {
			throw(MyException("Invalid food name", __LINE__));
		}
		CartItem cartitem(food_name, quantity);
		cart.push_back(cartitem);
	}
	void changeQuantityOfCartItem(int index, int quantity) {
		if (cart.GetSize() <= index || index < 0) {
			throw(MyException("Invalid index", __LINE__));
		}
		cart[index].setquantity(quantity);
	}

	void removeCartItem(string name) {
		int index = getIndexByName(name);
		if (index == -1) { throw MyException("Invalid name", __LINE__); }
		cart.pop_index(index);
	}

	// ümumi şot
	double getTotal() {
		double total = 0;
		for (size_t i = 0; i < cart.GetSize(); i++)
		{
			total += menu->getFoodByName(cart[i].getfood_name()).getfood_price() * cart[i].getquantity();
		}
		return total;
	}

	void show() {
		if (cart.is_empty()){
			cout << "Cart is empty!" << endl;
			return;
		}
		cout << "No.   Name " << "         Quantity" << "Total " << endl;
		for (size_t i = 0; i < cart.GetSize(); i++)
		{
			Food& food = menu->getFoodByName(cart[i].getfood_name());
			cout << ". " << setw(13) << food.getfood_name() << setw(4) << cart[i].getquantity() << setw(4) << food.getfood_price() * cart[i].getquantity() << endl;
		}
		cout << setw(28) << "Total: " << this->getTotal();
	}

	void CheckOut(User& user, Storage& storage) {
		// yoxlamlar
		// 1. sebet bos deyil
		// 2. userin balanci kifayet qederdi
		// 3. storagede mehsullar kifayet qederdi
		if (cart.is_empty()) { throw MyException("Cart is empty", __LINE__); }
		if (user.getbalance() < getTotal()) { throw MyException("Not enough balance", __LINE__); }
		checkStorage(storage);
		double total = getTotal();
		for (size_t i = 0; i < cart.GetSize(); i++)
		{
			Food& food = menu->getFoodByName(cart[i].getfood_name());
			for (size_t k = 0; k < food.getIngredientCount(); k++)
			{
				FoodIngredient& food_ingredient = food.getFoodIngredient(k);
				storage.DecreaseAmountOfProduct(food_ingredient.getname(), food_ingredient.getquantity() * cart[i].getquantity());
			}
		}
		user.withdraw(total);
		cart.clear();
	}

	void checkStorage(Storage& storage) {
		// butun yemeklere toplam istifade olunacaq miqdar
		MyVector<string> names;
		MyVector<double> kq;
		for (size_t i = 0; i < cart.GetSize(); i++)
		{
			Food& food = menu->getFoodByName(cart[i].getfood_name()); // reference yazilir kopya yaranmasin
			for (size_t k = 0; k < food.getIngredientCount(); k++)
			{
				FoodIngredient& food_ingredient = food.getFoodIngredient(k);
				double amount = food_ingredient.getquantity() * cart[i].getquantity();
				int index_in_names = -1;
				for (size_t j = 0; j < names.GetSize(); j++)
				{
					if (food_ingredient.getname() == names[j]) {
						index_in_names = j;
						break;
					}
				}
				if (index_in_names == -1) {
					names.push_back(food_ingredient.getname());
					kq.push_back(amount);
				}
				else {
					kq[index_in_names] += amount;
				}
			}
		}

		// muqayise
		for (size_t i = 0; i < names.GetSize(); i++)
		{
			if (storage.get_total_kqByName(names[i]) < kq[i]) {
				throw(MyException("Ingredient: " + names[i] + " not enough", __LINE__));
			}
		}
	}

	int getIndexByName(string name) {
		for (size_t i = 0; i < cart.GetSize(); i++)
		{
			if (cart[i].getfood_name() == name)
				return i;
		}
		return -1;
	}
};


class Restorant {
	MyVector<User*> users;
public:
	Restorant() { cout << "Restorant created" << endl; }
	void addUser(string username, string password) {
		int index = getIndexByName(username);
		if (index != -1)
			throw(MyException("Username was already used",__LINE__));
		User* user = new User(username,password);
		users.push_back(user);
		cout << "username added" << endl;
	}

	void removeUser(string username) {
		int index = getIndexByName(username);
		if (index == -1)
			throw(MyException("Username not exists", __LINE__));
		users.pop_index(index);
		cout << "username deleted" << endl;
	}

	void AddBalance(string username, double change) {
		int index = getIndexByName(username);
		if (index == -1)
			throw(MyException("Username not exists", __LINE__));
		users[index]->addBalance(change);
	}

	int getIndexByName(string name) {
		for (size_t i = 0; i < users.GetSize(); i++)
		{
			if (users[i]->getusername() == name) { return i; }
		}
		return -1;
	}
};


void main() {
	try
	{
		//Storage storage;
		//storage.addIngredientToStorage("tomato", 10, 2);
		//storage.addIngredientToStorage("potato", 20, 1);

		//Menu menu(&storage);
		//menu.addFoodToMenu("pizza_small", 10);
		//menu.AddIngredientToFood("pizza_small", "tomato", 0.5);

		//menu.addFoodToMenu("fries_big", 5);
		//menu.AddIngredientToFood("fries_big", "potato", 1);

		//menu.addFoodToMenu("burger_big", 8);
		//menu.AddIngredientToFood("burger_big", "tomato", 0.5);
		//menu.AddIngredientToFood("burger_big", "potato", 0.5);

		//menu.ShowMenu();
		//User user("username1", "password1");
		//Cart cart(&menu);
		//cart.addCartItem("pizza_small", 2);
		//cart.addCartItem("fries_big", 1);
		//cart.show();
		//Restorant restorant;
		//restorant.addUser("shahlyev", "2fff1213");
		//restorant.addUser("shahlyev7", "2fff1213");
		//restorant.AddBalance("shahlyev", 100);
		//Storage storage;
		//storage.load_ingredints_from_storage(storage.get_ingredients());
		//storage.addIngredientToStorage("tomato", 100, 2);
		//storage.addIngredientToStorage("potato", 10, 1);
		//storage.addIngredientToStorage("cherry", 5, 3.2);
		//storage.save_ingredients_in_storage(storage.get_ingredients());
	}
	catch (MyException& ex) 
	{
		ex.what();
	}
}