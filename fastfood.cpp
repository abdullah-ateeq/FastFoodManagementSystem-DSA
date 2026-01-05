// LIBRARIES
#include <iostream>
#include <string>
#include <queue>
#include <stdlib.h>
#include <fstream>
#include <sstream>

using namespace std;


fstream customer;

//            MAP OF TOWNS WITH ADDRESS
// TOWN 1 A ON MAP HAS SHOP = ADDRESS 0
// TOWN 2 B = ADDRESS 1
// TOWN 3 C = ADDRESS 2
// TOWN 4 D = ADDRESS 3
// TOWN 5 E = ADDRESS 4
// TOWN 6 F = ADDRESS 5

// number of veryices and storing it
#define V 6
int*distanceArray=new int[V];

/***************************** ADMIN LOGIN INFO ************************************/
// class for admin
class ADMIN{
    private:
    string admin_name;
    string admin_id;
    string admin_number;
    int admin_age;
    string admin_password;
    public:
    ADMIN(string name, string id, string num, int age, string pass):admin_name(name),admin_id(id),admin_number(num),admin_age(age),admin_password(pass){}
    
    // sales records analysis
    void salesRecord() {
        ifstream inputFile("salesRecord.txt"); 
        if (inputFile.is_open()) {
            string fileLine;
            cout << "Sales Records:" << "\n";
            // input for reading from the file
            while (getline(inputFile, fileLine)) {
                cout << fileLine << "\n";
            }
            inputFile.close(); 
        }
        else {
            cout << "Unable to open the SalesRecord.txt file." <<endl;;
        }
    }
    // searching a customer // uc
   /* void searchCustomer() {
        string searchNum;
        cout << "Enter contact number of the customer you want to search: ";
        cin.ignore();
        getline(cin, searchNum);
        ifstream inputFile("customers.txt");
        bool isFound = false;
        if (inputFile.is_open()) {
            string fileLine;
            Customer currentCustomer;
            while (getline(inputFile, fileLine)) {
                getline(inputFile, fileLine);
                currentCustomer.setCustomerName(fileLine);
                getline(inputFile, fileLine);
                currentCustomer.setCustomerPassword(fileLine);
                getline(inputFile, fileLine);
                currentCustomer.setCustomerId(fileLine);
                getline(inputFile, fileLine);
                currentCustomer.setPhoneNo(fileLine);
                if (currentCustomer.getCustomerName() == searchNum) {
                    isFound = true;
                    cout << "Name: " << currentCustomer.getCustomerName() << "\n";
                    cout << "Password: " << currentCustomer.getPassword() << "\n";
                    cout << "Username: " << currentCustomer.getCustomerId() << "\n";
                    cout << "Phone Number: " << currentCustomer.getPhoneNo() << "\n";
                    cout << "\n";
                }
            }
            inputFile.close();
            if (!isFound) {
               cout << "Customer with name '" << searchNum << "' not found." << "\n";
            }
        }
        else {
            cout << "Unable to open the customerRecords.txt file." << "\n";
        }
    }*/
    // records for customers
    void recordOfCustomers() {
        ifstream inputFile("customer.txt"); 
        if (inputFile.is_open()) {
            string fileLine;
            cout << "Customer Records:" << "\n";
            while (getline(inputFile, fileLine)) {
                cout << fileLine << "\n"; 
            }
            inputFile.close();
        }
        else {
            cout << "Unable to open the customer.txt file." << "\n";
        }
    }
    // update menu
    void updateMenu() {
        ofstream outputFile("menu.txt", ios::app); 
        if (outputFile.is_open()) {
            string pizzaName;
            int pizzaPrice;
            cout << "Enter the name of the pizza: ";
            cin.ignore();
            getline(cin, pizzaName); 
            cout << "Enter the price of the pizza: ";
            cin >> pizzaPrice;
            outputFile << "\n" << pizzaName << "\nRs: " << pizzaPrice << "\n";
            outputFile.close();
            cout << "Menu updated successfully!" << "\n";
        }
        else {
            cout << "Unable to open the menu.txt file." << endl;
        }
    }
    // update towns
};
// for admin options
void adminMenu(int& choice) {
	cout << "Enter choice:"<<endl;
	cout << "1: Update Menu"<<endl;
	cout << "2: Add Delivery Location"<<endl;
	cout << "3: Remove Delivery Location"<<endl;
	cout << "4: Analysis sales Record"<<endl;
	cout << "5: Viewing record of Customer"<<endl;
	cout << "6: Searching record of Customer"<<endl;
	cout << "7: Exit"<<endl;
	cin >> choice;
    system("clear");
    if (choice < 1 || choice > 7) {
		cout << "Invalid choice";
		adminMenu(choice);
	}
}
//checking line in file
bool doesLineExist(const string& id, const string& filename) {
	ifstream file(filename);
	string line;
	while (getline(file, line)) {
		if (line == id) {
			return true;
		}
	}
	return false;
}
// admin login info
bool adminLogin() {
	string fileName = "admin.txt";
	ifstream file(fileName);
	string adminId, pass;
	file.open("Admin.txt", ios::in);
	if (file.is_open()) {
		cout << "Enter your ID: ";
		cin.ignore();
		getline(cin, adminId);
		if (!doesLineExist(adminId, fileName)) {
			cout << "\n\n--------------404 ERROR ADMIN NOT FOUND-------------\n\n";
			return false;
		}
		cout << "Enter your password: ";
		getline(cin, pass);
		if (!doesLineExist(pass, fileName)) {
			cout << "\n-------------- Wrong Password----------------\n\n";
			return false;
		}
	}
	file.close();
	return true;

}
// SIGN UP
int AdminOrCustomer(int& choice) {
	cout << "Enter 1 for admin and 2 for customer\n";
	cout << "1: Admin"<<endl;
	cout << "2: Customer"<<endl;

	cin >> choice;
    system("clear");

	if (choice <= 0 || choice > 2) {
		cout << "\n---------------Invalid choice---------------\n\n";
		AdminOrCustomer(choice);
	}
    return choice;
}
/***************************** END ADMIN ************************************/

/***************************** END ADMIN ************************************/

/***************************** TYPES OF CUSTOMERS ************************************/
// CLASS HOME DELIVERY CUSTOMERS
class HOME_DELIVERY{
    public:
    string contact_number;
    int town_number;
    string customer_name;
    string pizza;
    HOME_DELIVERY(){};
    // parametrized costructor
    HOME_DELIVERY(string num,int addr,string name,string piz):contact_number(num),town_number(addr),customer_name(name),pizza(piz){}
    // for priority based on addr
    bool operator>(const HOME_DELIVERY& other) const {
        return town_number > other.town_number;
    }
    // display for dine in customers
    void display_delivery() const{
        cout<<"NAME : "<<customer_name<<endl;
        cout<<"CONTACT INFO: "<<contact_number<<endl;
        cout<<"TOWN ADDRESS DISTANCE FROM SHOP: "<<town_number<<"km"<<endl;
        cout<<"DELIVERY CHARGES: "<<town_number*30<<"pkr"<<endl;
        cout<<"PIZZA SERVED: "<<pizza<<endl;
        cout<<"HOME_DELIVERY CUSTOMER"<<endl;
    }
};
//CLASS HOME ORDER
class HOME_ORDER {
    private:
        priority_queue<HOME_DELIVERY, vector<HOME_DELIVERY>, greater<HOME_DELIVERY> > list_of_deliveries;
    public:
    HOME_ORDER(){}
    // seting order on the basis of priority
    void setHome(){
        int addr;
        string name,pizza,number;
        cout<<"ENTER YOUR NAME: "<<endl;
        cin>>name;
        cout<<"ENTER YOUR CONTACT INFO: "<<endl;
        cin>>number;
        cout<<"// TOWN 1 A ON MAP HAS SHOP = ADDRESS 0 IT IS NOT AN OPTION"<<endl;
        cout<<"// TOWN 2 B ON MAP = ADDRESS 1"<<endl;
        cout<<"// TOWN 3 C ON MAP = ADDRESS 2"<<endl;
        cout<<"// TOWN 4 D ON MAP = ADDRESS 3"<<endl;
        cout<<"// TOWN 5 E ON MAP = ADDRESS 4"<<endl;
        cout<<"// TOWN 6 F ON MAP = ADDRESS 5"<<endl;
        cout<<endl;
        cout<<"ENTER TOWN ADDRESS OF CUSTOMER: "<<endl;
        cin>>addr;
        if(addr<=0||addr>5){
            cout<<"INVALID TOWN ADDRESS"<<endl;
            return;
        }

        cout<<"ENTER PIZZA FLAVOUR: "<<endl;
        cin>>pizza;

        cin.ignore();
        customer<<"HOME_DELIVERY"<<endl;
        customer<<"NAME : "<<name<<endl;
        customer<<"CONTACT INFO: "<<number<<endl;
        customer<<"PIZZA SERVED: "<<pizza<<endl;
        customer<<"TOWN ADDRESS DISTANCE FROM SHOP: "<<addr<<"km"<<endl;
        customer<<"DELIVERY CHARGES: "<<addr*30<<"rs"<<endl;
        customer<<"**************************"<<endl;

        // extracting shortest distance
        addr=distanceArray[addr];

        list_of_deliveries.push(HOME_DELIVERY(number,addr,name,pizza));
        system("clear");

    }
    // displaying list for walked customers
    void displayDeliveries() {
        while (!list_of_deliveries.empty()) {
            HOME_DELIVERY walked=list_of_deliveries.top();
            list_of_deliveries.pop();
            walked.display_delivery();
        }
    }
};

// CLASS WAlk IN CUSTOMERS
class WALK_IN_CUSTOMERS{
    public:
    string contact_number;
    int customer_age;
    string customer_name;
    string pizza;
    WALK_IN_CUSTOMERS(){};
    // parametrized costructor
    WALK_IN_CUSTOMERS(string num,int age,string name,string piz):contact_number(num),customer_age(age),customer_name(name),pizza(piz){}
    // for priority based on age
    bool operator<(const WALK_IN_CUSTOMERS& other) const {
        return customer_age < other.customer_age;
    }
    // display for dine in customers
    void display_walked() const{
        cout<<"NAME : "<<customer_name<<endl;
        cout<<"CONTACT INFO: "<<contact_number<<endl;
        cout<<"AGE OF CUSTOMER: "<<customer_age<<"years"<<endl;
        cout<<"PIZZA SERVED: "<<pizza<<endl;
        cout<<"WALK_IN_CUSTOMER"<<endl;
    }
};
//class walk order
class WALK_ORDER {
    private:
    priority_queue<WALK_IN_CUSTOMERS> list_of_walking;
    public:
    WALK_ORDER(){}
    // seting order on the basis of priority
    void setWalkIn(){
        int age;
        string name,pizza,number;
        cout<<"ENTER YOUR NAME: "<<endl;
        cin>>name;
        cout<<"ENTER YOUR CONTACT INFO: "<<endl;
        cin>>number;
        cout<<"ENTER AGE OF CUSTOMER: "<<endl;
        cin>>age;
        if(age<=0){
            cout<<"INVALID AGE"<<endl;
            return;
        }
        cout<<"ENTER PIZZA FLAVOUR: "<<endl;
        cin>>pizza;

        cin.ignore();
        customer<<"WALK_IN_CUSTOMER"<<endl;
        customer<<"NAME : "<<name<<endl;
        customer<<"CONTACT INFO: "<<number<<endl;
        customer<<"AGE OF CUSTOMER: "<<age<<"years"<<endl;
        customer<<"PIZZA SERVED: "<<pizza<<endl;
        customer<<"**************************"<<endl;

        list_of_walking.push(WALK_IN_CUSTOMERS(number,age,name,pizza));
        system("clear");
    }
    // displaying list for walked customers
    void displayWalkings() {
        while (!list_of_walking.empty()) {
            WALK_IN_CUSTOMERS walked=list_of_walking.top();
            list_of_walking.pop();
            walked.display_walked();
        }
    }
};

// CLASS DINE IN CUSTOMERS
class DINE_IN_CUSTOMERS{
    public:
    string contact_number;
    int table_number;
    string customer_name;
    string pizza;
    DINE_IN_CUSTOMERS(){};
    // parametrized costructor
    DINE_IN_CUSTOMERS(string num,int table,string name,string piz):contact_number(num),table_number(table),customer_name(name),pizza(piz){}
    // display for dine in customers
    void display_dined(){
        cout<<"NAME : "<<customer_name<<endl;
        cout<<"CONTACT INFO: "<<contact_number<<endl;
        cout<<"TABLE NUMBER: "<<table_number<<endl;
        cout<<"PIZZA SERVED: "<<pizza<<endl;
    }
};
// class order for dine in customers
class DINE_ORDER{
    private:
    queue<DINE_IN_CUSTOMERS> list_of_dining;
    public:
    DINE_ORDER(){}
    // seting order for dine in
    void setDineIn(){
        int table;
        string name,pizza,number;
        cin.ignore();
        cout<<"ENTER YOUR NAME: "<<endl;
        cin>>name;
        cout<<"ENTER YOUR CONTACT INFO: "<<endl;
        cin>>number;
		//customer << number << "\n";
        cout<<"ENTER TABLE NUMBER: "<<endl;
        cin>>table;
        if(table<=0){
            cout<<"NO TABLE FOUND"<<endl;
            return;
        }
        cout<<"ENTER PIZZA FLAVOUR: "<<endl;
        cin>>pizza;

        cin.ignore();
        customer<<"DINE_IN_CUSTOMER"<<endl;
        customer<<"NAME : "<<name<<endl;
        customer<<"CONTACT INFO: "<<number<<endl;
        customer<<"PIZZA SERVED: "<<pizza<<endl;
        customer<<"**************************"<<endl;

        list_of_dining.push(DINE_IN_CUSTOMERS(number,table,name,pizza));
        system("clear");

    }
    // display ordered list of dining customers
    void displayDinings(){
        while(!list_of_dining.empty()){
           list_of_dining.front().display_dined();
           list_of_dining.pop();
        }
    }
};

// customer registeration setup
void registerAccount() {
	system("clear");
	string fileName = "regCustomers.txt";
	cout << "\n***** REGESTRATION *****\n";
	cout << "\nPlease register your account \n";
	customer.open("regCustomers.txt", ios::app);
	if (customer.is_open()) {
		string name, password, num;
        cin.ignore();
		cout << "ENTER NAME: ";
        cin>>name;
        cout << "ENTER CONTACT NUMBER: ";
		cin>>num;
		cout << "ENTER PASWWORD\n";
        cin>>password;
	
        customer << name << "\n";
        customer << num << "\n";
        customer << password << "\n";
        customer<<"------------"<<endl;
	}
    customer.close();
}
// menu for customer old or new
void showMenuForCustomer(int& choice) {
	system("clear");
	cout << "ENTER OPTION BELOW:\n";
	cout << "1: Register\n";
	cout << "2: Login\n";
	cin >> choice;
	if (choice < 1 || choice > 2) {
		cout << "\n---------------INVALID---------------\n\n";
		showMenuForCustomer(choice);
	}
}
// customer login accout
bool loginAccount() {
	system("clear");
	cout << "------------ENTER LOGIN INFO-------------\n\n";
	string num, password;
	string fileName = "regCustomers.txt";
	customer.open("regCustomers.txt", ios::in);
	cin.ignore();
	cout << "ENTER CONTACT NUMBER: ";
	cin>>num;
	if (!doesLineExist(num, "regCustomers.txt")) {
		cout << "\n------------ID DOESNOT EXIST-------------\n";
		return false;
	}
	cout << "ENTER PASSWORD: ";
	cin>>password;
	if (!doesLineExist(password, fileName)) {
		cout << "\n--------------WRONG PASSWORD--------------\n\n";
		return false;
	}
	cout << "\n---------LOGED IN----------\n\n";
	return true;
}
//:::::::::::::::::::::::::
// main home delivery
void orderHomeDelivery() {
    //setingTowns();

    HOME_ORDER homeCustomers;
    int i=0;
    do{
        homeCustomers.setHome();
        cout<<"ENTER 1 TO FOR NEXT HOME DELIVERY ORDER 0 FOR NO ORDER"<<endl;
        cin>>i;
        system("clear");

    }while(i!=0);
    //homeCustomers.displayDeliveries();
}
// MAIN FOR WALK IN CUSTOMERS
void orderWalkin() {
    WALK_ORDER walkedCustomer;
    int i=0;
    do{
        walkedCustomer.setWalkIn();
        cout<<"ENTER 1 TO FOR NEXT WALK IN CUSTOMER 0 FOR NO CUSTOMERS"<<endl;
        cin>>i;
        system("clear");
    }while(i!=0);
    //walkedCustomer.displayWalkings();

}
// MAIN OF DINE IN CUSTOMERS
void orderDinein() {
    DINE_ORDER dinedCustomer;
    int i=0;
    do{
        
        dinedCustomer.setDineIn();
        cout<<"ENTER 1 TO FOR NEXT DINE IN CUSTOMER 0 FOR NO CUSTOMERS"<<endl;
        cin>>i;
        system("clear");

    }while(i!=0);
    //dinedCustomer.displayDinings();
}
// SETING CUSTOMERS ORDER
void setCustomersOrder(){
    int type;
    cout<<"\nTYPE OF CUSTOMER:\n1.HOME DELIVERY\n2.WALK IN\n3.DINE_IN"<<endl;
    cin>>type;
    switch (type){
        case 1 :
        orderHomeDelivery();
        break;
        case 2 :
        orderWalkin();
        break;
        case 3:
        orderDinein();
        break;
        default:
        cout<<"WRONG CHOICE! TRY AGAIN."<<endl;
    }
}

/*****************************END OF CUSTOMER ************************************/

/***************************** DIJKSTRA ALGORITHM ************************************/ 
// shortest path tree
int minDistance(int dist[], bool sptSet[]){
    // Initialize min value
    int min = INT_MAX, min_index;
    for (int v = 0; v < V; v++){
        if (sptSet[v] == false && dist[v] <= min){
            min = dist[v], min_index = v;
        }
    }
    return min_index;
}
// function to display short path
void printSolution(int dist[]){
    //cout << "Vertex \t \t \t Distance from Source" << endl;
    for (int i = 0; i < V; i++){
        //cout << i << " \t\t\t\t" << dist[i] << endl;
        distanceArray[i]=dist[i];
    }
}
//Dijkstra's Algorithm
void dijkstra(int graph[V][V], int src){
    int dist[V]; 
    bool sptSet[V]; 
    // Initialize all distances as INFINITE and stpSet[] as false
    for (int i = 0; i < V; i++){
        dist[i] = INT_MAX, sptSet[i] = false;
    }
    // Distance of source vertex from itself is always 0
    dist[src] = 0;
    // Find shortest path for all vertices
    for (int count = 0; count < V - 1; count++){
        int u = minDistance(dist, sptSet);
        sptSet[u] = true;
        // Updating dist value of the adjacent vertices
        for (int v = 0; v < V; v++){
            // manuplating with weights
            if (!sptSet[v] && graph[u][v] && dist[u] != INT_MAX && dist[u] + graph[u][v] < dist[v]){
                dist[v] = dist[u] + graph[u][v];
            }
        }

    }
    printSolution(dist);
}
/*****************************END OF DIJKSTRA ************************************/

/***************************** TOWN SETTINGS ************************************/

// CLASS FOR TOWN GRAPGHS
class Town_Graph{
    private:
    int no_of_towns;
    string townNames[V];
    int adjacencyMatrix[V][V];
    // Function to find the index of a town in the array
    int findtownIndex(const string& townName) const {
        for (int i = 0; i < no_of_towns; ++i) {
            if (townNames[i] == townName) {
                return i;
            }
        }
        return -1;
    }
    public:
    // parametrized constructor
    Town_Graph() : no_of_towns(0) {
        for (int i = 0; i < V; ++i) {
            for (int j = 0; j < V; ++j) {
                adjacencyMatrix[i][j] = 0;
            }
        }
    }
    // Function to add a town to the graph
    void addTown(const string& townName) {
        if (no_of_towns < V) {
            townNames[no_of_towns] = townName;
            no_of_towns++;
        } else {
            cout << "Cannot add more Towns"<<endl;
        }
    }
    // Function to add an undirected edge between two towns
    void addEdge(const string& town1, const string& town2,int dist) {
        int i1 = findtownIndex(town1);
        int i2 = findtownIndex(town2);
        if (i1 != -1 && i2 != -1) {
            adjacencyMatrix[i1][i2] = dist;
            adjacencyMatrix[i2][i1] = dist; 
        } else {
            std::cout << "Invalid Town names"<<endl;
        }
    }
    // Function to display the adjacency matrix
    void displayGraph() const {
        cout << "MAP OF THE town'S TOWNS: "<<endl;
        for (int i = 0; i < no_of_towns; ++i) {
            for (int j = 0; j < no_of_towns; ++j) {
                cout << adjacencyMatrix[i][j] << " ";
            }
            cout <<endl;
        }
    }
    //dijsktra graph
    void shortDistance(){
        dijkstra(adjacencyMatrix, 0);
    }
};

// set town to city function
void setingTowns(){
    Town_Graph town;

    // Adding towns to the city
    town.addTown("town1"); //a
    town.addTown("town2"); //b
    town.addTown("town3"); //c
    town.addTown("town4"); //d
    town.addTown("town5"); //e
    town.addTown("town6"); //f

    // Adding edges between towns in a city
    town.addEdge("town1", "town2",7); //a-b
    town.addEdge("town1", "town3",9); //a-c
    town.addEdge("town1", "town6",14); //a-f

    town.addEdge("town2", "town3",10); //b-c
    town.addEdge("town2", "town4",15); //b-d

    town.addEdge("town3", "town4",11); //c-d
    town.addEdge("town3","town6",2); //c-f

    town.addEdge("town4", "town5",6); //d-e

    town.addEdge("town5", "town6",9); //e-f
   
    // Displaying the adjacency matrix of the graph
    //town.displayGraph();
    town.shortDistance();
}
/*****************************END OF TOWN SETTINGS ************************************/

/***************************** WLCOME FUNCTION ************************************/
void welcome(){
    cout << "**********************************************************" << endl;
    cout << "**********************************************************" << endl;
    cout << "****           W   E   L   C   O   M   E              ****" << endl;
    cout << "**********************************************************" << endl;
    cout << "****             MOYE MOYE PIZZA HOUSE                ****" << endl;
    cout << "**********************************************************" << endl;
    cout << "****       YAHN DIL DEEKHA JATA HAY JAIB NAHI         ****" << endl;
    cout << "**********************************************************" << endl;
    cout << "**********************************************************" << endl;
}
/***************************** WELCOME END ************************************/

/***************************** INTAIL MENU END ************************************/

/***************************** MENU END ************************************/


/***************************** MAIN FUNCTION ************************************/

void DisplayMenu(){
    cout<<"#######################################################"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#                  MOYE  MOYE  PIZZA                   #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"########################################################"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#                DELECIOUS PIZZA DEALS                 #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"########################################################"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#                        M E N U                       #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#              MU MAY PANI LANAY WALY MODES            #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#     1. MOYE MOYE SPECIAL           200RS             #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#     2. MAKHAN MALI                 199RS             #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#     3. INKI PINKI                  170RS             #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#     4. DOAST KAY PAISOON KA        300RS             #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#     5. APNAY PAISOON KA            100RS             #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#     6. FOR SHEIKHS                  20RS             #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#     7. CROWN CRUST                 150RS             #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#     8. STUFF CRUST                 120RS             #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#     9. KABAB CRUST                 130RS             #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#    10. JAIB KHALI PIZZA            350RS             #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"#         ALL FLAVORS COMES IN STANDARD SIZE           #"<<endl;
    cout<<"#                                                      #"<<endl;
    cout<<"########################################################"<<endl;
    

}

void loginCustomer(){
    loginAccount();
}
void adminSetUp(){
    /*
    ADMIN INFO
    Abdullah Ateeq
    22cs661
    @bdull@h661
    03314384839
    19
    */
	ADMIN admin("Abdullah Ateeq", "22cs661", "03314384839", 19, " @bdull@h661");
	int choice=AdminOrCustomer(choice);
	if (choice == 1) {
        //login admin
		if(adminLogin()){
			do {
				adminMenu(choice);
				if (choice == 1) {
				    admin.updateMenu();
				}
                /*if (choice == 2) {
				    admin.addDeivery();
                        //  uc

				}*/
                /*
                if (choice == 3) {
				    admin.removeDelivery();
                        //  uc

				}*/
				if (choice == 4) {
				    admin.salesRecord();
				}
				if (choice == 5) {
				    admin.recordOfCustomers();
                        // records customer in file uc

				}
				if (choice == 6) {
				    	//admin.searchCustomer();
                        // searchs customer in file uc
				}
			} while (choice != 7);
        }
	}
    //customer login or registration choice 2
    if(choice==2){
        int r=0;
        cout<<"ENTER 1 : IF YOU ARE NEW CUSTOMER AND ENTER  2 : IF YOU ARE OLD CUSTOMER"<<endl;
        cin>>r;
        if(r==1){
            registerAccount();
        }
        else if(r==2){
            loginAccount();
        }
        else{
            cout<<"INVALID INPUT"<<endl;
            return;
        }

        //see menu

        // setting order
        int i=0;
        string fileName = "customers.txt";
	    customer.open("customers.txt",  ios::app);
        do{
            setCustomersOrder();
            cout<<"ENTER 1 TO FOR NEXT CUSTOMER 0 FOR NO CUSTOMERS"<<endl;
            cin>>i;
            system("clear");
        }while(i!=0);
    }

}

int main(){
    // WELCOME
    welcome();
    cin.ignore();
    system("clear");

    DisplayMenu();
    cin.ignore();
    
    adminSetUp();   
    // END
}