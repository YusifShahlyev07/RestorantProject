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
class Restorant;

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

	void changePriceOfIngredient(string name, double price) {
		int index = GetIndexByName(name);
		if (index == -1)
		{
			throw(MyException(name + " is not in storage",__LINE__));
		}
		ingredients[index].setprice(price);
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

	void save_ingredients_in_storage(string path = "storage.txt") {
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

	void load_ingredints_from_storage(string path = "storage.txt") {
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
			return;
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
		if (food.GetSize() == 0) {
			cout << "No ingredient added!" << endl;
			return;
		}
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

	void ShowMenu(bool is_admin) {
		int counter = 0;
		for (size_t i = 0; i < foods.GetSize(); i++) {
			if (foods[i].IsValid() || is_admin) {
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

	void SaveToFile(string path = "menu.txt") {
		ofstream fs(path, ios::out);
		if (fs.is_open()) {
			for (size_t i = 0; i < foods.GetSize(); i++)
			{
				fs << foods[i].getfood_name() << '#' << foods[i].getfood_price();
				for (size_t k = 0; k < foods[i].getIngredientCount(); k++)
				{
					FoodIngredient& food_ingredient = foods[i].getFoodIngredient(k);
					fs <<'#'<< food_ingredient.getname() << '#' << food_ingredient.getquantity();
				}
				fs << '\n';
			}
		}
		else {
			throw(MyException("File couldn't open", __LINE__));
		}
	}

	void loadFromFile(string path = "menu.txt") {
		ifstream fs(path);
		if (fs.is_open()) {
			string row;
			while (getline(fs, row)) {
				string ingredient, quantity, food_name, food_price;
				stringstream ss(row);
				getline(ss, food_name, '#');
				getline(ss, food_price, '#');
				addFoodToMenu(food_name, stod(food_price));

				while (getline(ss, ingredient, '#') && getline(ss, quantity, '#')) {
					AddIngredientToFood(food_name, ingredient, stod(quantity));
				}
			}
		}
		else {
			return;
		}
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

	void setbalance(double balance) {
		if (balance >= 0) { this->balance = balance; return; }
		throw(MyException("Invalid balance", __LINE__));
	}

	void addBalance(double balance) {
		if (balance > 0) {
			this->balance += balance;
			return;
		}
		throw(MyException("Invalid balance", __LINE__));
	}

	void withdraw(double amount) {
		setbalance(getbalance() - amount);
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
		if (food_name.length() > 4) {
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
		bool cartitem_in_cart = false;
		for (size_t i = 0; i < cart.GetSize(); i++)
		{
			if (cart[i].getfood_name() == food_name) {
				cart[i].setquantity(cart[i].getquantity() + quantity);
				cartitem_in_cart = true;
				break;
			}
		}
		if (!cartitem_in_cart) {
			CartItem cartitem(food_name, quantity);
			cart.push_back(cartitem);}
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
		cout << setw(28) << "Total: " << this->getTotal() << endl;
	}

	double CheckOut(User& user, Storage& storage) {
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
		return total;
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
	Storage *storage;
	MyVector<User*> users;
	double budget;
public:
	Restorant(Storage* storage) {
		this->storage = storage;
		this->budget = 0;
	}

	void setbudget(double budget) {
		if (budget >= 0) { this->budget = budget; return; }
		throw(MyException("Invalid input", __LINE__));
	}

	double getbudget() const { return this->budget; }

	void IncreaseBudget(double budget) {
		if (budget > 0) { this->setbudget(this->getbudget() + budget); return; }
		throw(MyException("Invalid input", __LINE__));
	}

	void checkOut(User& user, Cart& cart) {
		double total = cart.CheckOut(user, *storage);
		IncreaseBudget(total);
	}

	void addIngredientToStorage(string name, double kq, double price) {
		if (kq * price > budget) throw MyException("Budget is not enough", __LINE__);
		int index = storage->GetIndexByName(name);
		if (index == -1) {
			Ingredient ingredient(name, kq, price);
			storage->get_ingredients().push_back(ingredient);
		}
		else {
			storage->get_ingredients()[index].add_quantity(kq);
		}
		DeductFromBudget(kq * price);
	}

	void DeductFromBudget(double money) {
		if (money >= 0) {
			if (budget >= money) {
				this->setbudget(this->getbudget() - money);
				return;
			}
			throw(MyException("Budget is not enough", __LINE__));
		}
		else{ throw(MyException("Invalid input", __LINE__)); }
	}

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
		delete users[index];
		users.pop_index(index);
		cout << "username deleted" << endl;
	}

	int getIndexByName(string name) {
		for (size_t i = 0; i < users.GetSize(); i++)
		{
			if (users[i]->getusername() == name) { return i; }
		}
		return -1;
	}

	void showRestaurantState() {
		cout << "Budget: " << this->budget << endl;
		cout << "Number of users: " << this->users.GetSize() << endl;
		cout << "Storage: \n"; 
		cout << "Name                 Kq" << endl;
		short space;
		for (size_t i = 0; i < storage->get_ingredients().GetSize(); i++)
		{
			space = 21 - storage->get_ingredients()[i].getname().length();
			cout << storage->get_ingredients()[i].getname(); 
			for (short i = 0; i < space; i++)
			{
				cout << ' ';
			}
			cout<< storage->get_ingredients()[i].get_total_kq() << endl;
		}
	}

	void saveUsers(string path = "users.txt") {
		ofstream fs(path);
		if (!fs.is_open()) 
			throw MyException("File couldn't open", __LINE__);
		for (size_t i = 0; i < users.GetSize(); i++)
			fs << users[i]->getusername() << '#' << users[i]->getpassword() << '#' << users[i]->getbalance() << '\n';
	}

	void loadUsers(string path = "users.txt") {
		ifstream fs(path);
		if (!fs.is_open())
			return;
		string row;
		while (getline(fs, row)) {
			if (row.empty()) continue;
			string username, password, balance;
			stringstream ss(row);
			getline(ss, username, '#');
			getline(ss, password, '#');
			getline(ss, balance);
			User* user = new User(username, password);
			user->setbalance(stod(balance));
			users.push_back(user);
		}
	}

	void signUp(string username, string password) {
		addUser(username, password);
		saveUsers();
	}

	User* login(string username, string password) {
		int index = getIndexByName(username);
		if (index == -1 || users[index]->getpassword() != password)
			throw MyException("Wrong username or password", __LINE__);
		return users[index];
	}

	void saveBudget(string path = "budget.txt") {
		ofstream fs(path);
		if (!fs.is_open()) 
			throw MyException("File couldn't open", __LINE__);
		fs << budget;
	}

	void loadBudget(string path = "budget.txt") {
		ifstream fs(path);
		if (!fs.is_open())
			return;
		double balance;
		if (fs >> balance) 
			this->budget = balance;
	}

	~Restorant() {
		for (size_t i = 0; i < users.GetSize(); i++)
		{
			delete users[i];
		}
	}
};


void main() {
	try
	{
		const string admin_password = "admin";
		Storage storage;
		storage.load_ingredints_from_storage();
		Restorant restorant(&storage);
		Menu menu(&storage);
		restorant.loadBudget();
		restorant.loadUsers();
		menu.loadFromFile();

		char choice;
		do
		{
			cout << "Welcome\n1. Admin\n2. User\n0. Exit\nChoice: ";
			cin >> choice;
			if (choice == '1') {
				string password;
				cout << "Enter password:";
				cin >> password;
				if (admin_password != password) {
					cout << "Wrong password" << endl;
					continue;
				}
				char admin_choice;
				do
				{
					try
					{
						system("cls");
						cout << "0. Exit\n1. Add Ingredient\n2. Increase ingredient quantity\n3. Change Ingredient price\n4. Add Food\n";
						cout << "5. Remove Food\n6. Change Food name\n7. Add Ingredient to food\n8. Remove Ingredient form Food\n9. Show Menu\na. Show Restaurant state\nb. Show Storage\nc. Increase budget\nChoice: ";
						cin >> admin_choice;
						system("cls");
						if (admin_choice == '1') {
							string name;
							double kq, price;
							cout << "Ingredient name: ";
							cin.ignore();
							getline(cin, name);
							cout << "Kq: ";
							cin >> kq;
							cout << "price: ";
							cin >> price;
							restorant.addIngredientToStorage(name, kq, price);
							storage.save_ingredients_in_storage();
							restorant.saveBudget();
						}
						else if (admin_choice == '2') {
							string name;
							double kq;
							cout << "Ingredient name: ";
							cin.ignore();
							getline(cin, name);
							cout << "Kq: ";
							cin >> kq;
							int index = storage.GetIndexByName(name);
							if (index == -1)
								throw MyException(name + " is not in storage", __LINE__);
							double price = storage.get_ingredients()[index].getprice();
							restorant.addIngredientToStorage(name, kq, price);
							storage.save_ingredients_in_storage();
							restorant.saveBudget();
						}
						else if (admin_choice == '3') {
							string name;
							double price;
							cout << "Ingredient name: ";
							cin.ignore();
							getline(cin, name);
							cout << "price: ";
							cin >> price;
							storage.changePriceOfIngredient(name, price);
							storage.save_ingredients_in_storage();
						}
						else if (admin_choice == '4') {
							string name;
							double price;
							cout << "Name: ";
							cin.ignore();
							getline(cin, name);
							cout << "price: ";
							cin >> price;
							menu.addFoodToMenu(name, price);
							menu.SaveToFile();
						}
						else if (admin_choice == '5') {
							string name;
							cout << "Name: ";
							cin.ignore();
							getline(cin, name);
							menu.removeFood(name);
							menu.SaveToFile();
						}
						else if (admin_choice == '6') {
							string old_name, new_name;
							cout << "Old food name: ";
							cin.ignore();
							getline(cin, old_name);
							cout << "new food name: ";
							getline(cin, new_name);
							menu.changeFoodName(old_name, new_name);
							menu.SaveToFile();
						}
						else if (admin_choice == '7') {
							string food_name, ingredient_name;
							double quantity;
							cout << "Old food name: ";
							cin.ignore();
							getline(cin, food_name);
							cout << "Ingredient name: ";
							getline(cin, ingredient_name);
							cout << "Quantity: ";
							cin >> quantity;
							menu.AddIngredientToFood(food_name, ingredient_name, quantity);
							menu.SaveToFile();
						}
						else if (admin_choice == '8') {
							string food_name, ingredient_name;
							cout << "Old food name: ";
							cin.ignore();
							getline(cin, food_name);
							cout << "Ingredient name: ";
							getline(cin, ingredient_name);
							menu.removeIngredientFromFood(food_name, ingredient_name);
							menu.SaveToFile();
						}
						else if (admin_choice == '9') {
							menu.ShowMenu(true);
							system("pause");
						}
						else if (admin_choice == 'a') {
							restorant.showRestaurantState();
							system("pause");
						}
						else if (admin_choice == 'b') {
							storage.Show();
							system("pause");
						}
						else if (admin_choice == 'c') {
							double money;
							cout << "Amount: ";
							cin >> money;
							restorant.IncreaseBudget(money);
							restorant.saveBudget();
						}
						else if (admin_choice == '0') {
							break;
						}
						else { cout << "Wrong choice input" << endl; }
					}
					catch (MyException ex)
					{
						ex.what();
						system("pause");
						cin.clear();
					}
					
				} while (true);
			}
			else if (choice == '2') {
				User* user = nullptr;
				try {
					char c;
					cout << "1. Sign Up\n2. Sign In\n0.Back\nChoice: ";
					cin >> c;
					if (c == '1'||c=='2') {
						string username, password;
						cout << "username: ";
						cin >> username;
						cout << "password: ";
						cin >> password;
						if (c == '1') {
							restorant.signUp(username, password);
						}
						user = restorant.login(username, password);
					}
				}
				catch (MyException ex) {
					ex.what();
					cin.clear();
				}
				if (user != nullptr) {
					Cart cart(&menu);
					char user_choice;
					do
					{
						try
						{
							system("cls");
							cout << "1. Show menu\n2. Add to cart\n3. Remove from cart\n4. Show Cart\n5. Checkout\n6. Show Balance\n7. Add Balance\n0. Exit\nChoice: ";
							cin >> user_choice;
							if (user_choice == '1') {
								menu.ShowMenu(false);
								system("pause");
							}
							else if (user_choice == '2') {
								string food_name;
								int quantity;
								cout << "Enter food_name: ";
								cin.ignore();
								getline(cin, food_name);
								cout << "quantity: ";
								cin >> quantity;
								cart.addCartItem(food_name, quantity);
							}
							else if (user_choice == '3') {
								string food_name;
								cout << "Enter food_name";
								cin.ignore();
								getline(cin,food_name);
								cart.removeCartItem(food_name);
							}
							else if (user_choice == '4') {
								cart.show();
								system("pause");
							}
							else if (user_choice == '5') {
								cart.CheckOut(*user, storage);
								restorant.saveUsers();
								restorant.saveBudget();
								storage.save_ingredients_in_storage();
								cout << "order completed" << endl;
								system("pause");
							}
							else if (user_choice == '6') {
								cout << "Balance: " << user->getbalance()<<endl;
								system("pause");
							}
							else if (user_choice == '7') {
								double balance;
								cout << "Enter money: ";
								cin >> balance;
								user->addBalance(balance);
								restorant.saveUsers();
							}
							else if (user_choice == '0') {
								break;
							}
							else { cout << "Wrong choice input!" << endl; }
						}
						catch (MyException ex)
						{
							ex.what();
							system("pause");
							cin.clear();
						}
					} while (true);
				}
			}
			else if (choice == '0') {
				cout << "Changes saved..." << endl;
				break;
			}
			else {
				cout << "Wrong choice input" << endl;
			}
		} while (true);
	}
	catch (MyException& ex) 
	{
		ex.what();
		system("pause");
		cin.clear();
	}
}