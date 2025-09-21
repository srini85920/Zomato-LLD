/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <bits/stdc++.h>
using namespace std;

class menuList{
  int id;
  string name;
  double price;
  public:
  menuList(int i,string n,double p):id(i),name(n),price(p){}
  double getPrice(){
      return price;
  }
  string getName(){
      return name;
  }
  int getID(){
      return id;
  }
};

class Restaurant{
    int id;
    string name;
    string loc;
    vector<menuList*>menu;
    
    public:
    Restaurant(int Id,string Name,string Loc,vector<menuList*>m):id(Id), name(Name),loc(Loc),menu(m){}
    int getID(){
        return id;
    }
    string getName(){
      return name;
    }
    string getLoc(){
        return loc;
    }
    vector<menuList*>getMenu(){
       return menu;
    }  
    bool isOpen(int ID){
        return id==ID;
    }
};

//this guy should be singleton so i don't have redudency 
class restaurantManager{
    restaurantManager(){}
    static restaurantManager*instance;
    
    restaurantManager(const restaurantManager&)=delete;//to delete default copy constructor
    restaurantManager &operator=(const restaurantManager&)=delete;
    
    
    vector<Restaurant*>restaurants;
    
    static mutex mtx;
   
    public:
    static restaurantManager*getInstance(){
        lock_guard<std::mutex>lock(mtx);
        if(instance==NULL){
            instance=new restaurantManager();
        }
        return instance;
    }
    
    
   
    void addRestaurant(Restaurant*r){
        restaurants.push_back(r);
    }
    //since vector<Restaurant*> it is pointer type i can't access with . i need -> this 
    void updateRestaurant(int id,Restaurant*newR){
        for(auto &res:restaurants){
            if(res->getID()==id){
                res=newR;
                return;
            }
        }
    }
    vector<Restaurant*>search(string loc){
        vector<Restaurant*>result;
        for(auto &res:restaurants){
            if(res->getLoc()==loc){
                result.push_back(res);
            }
        }
        return result;
    }
    
    bool isOpen(int id){
        for(auto &res:restaurants){
            if(res->isOpen(id))return true;
        }
        return false;
    }
    
};
restaurantManager*restaurantManager::instance=NULL;
mutex restaurantManager::mtx;

//now i will focus on user then cart and order

class Cart{
    int id;
    string resName;
    vector<menuList*>items;
    public:
    Cart(int i,string n):id(i),resName(n){}
    
    void addToitem(menuList*item){
        items.push_back(item);
    }
    void removeItem(menuList*item){
        auto it=find(items.begin(),items.end(),item);
        if(it!=items.end()){
            items.erase(it);
            return;
        }
    }
    void clearCart(){
       items.clear();
    }
    bool isCartempty(){
        return items.empty();
    }
    vector<menuList*>getItems(){
        return items;
    }
    
};
class User{
    int id;
    string name;
    string phn;
    string loc;
    Cart *cart;
    public:
    User(int i,string n,string p,string l,Cart*c):id(i),name(n),phn(p),loc(l),cart(c){}
    int getID(){
        return id;
    }
    string getName(){
        return name;
    }
    string getPHN(){
        return phn;
    }
    string getLoc(){
        return loc;
    }
    void addtoCart(menuList*item){
       cart->addToitem(item);
    }
    Cart*getCart(){
        return cart;
    }
};

class Order{
    int id;
    User*user;
  
    double total;
    Restaurant*res;
    string status;
    vector<menuList*>menu;
    public:
    Order(int oid,User*u,double t,Restaurant*r,vector<menuList*>m):
            id(oid),user(u),total(t),res(r),status("created"),menu(m){}
            
    void setStatus(string state){
        status=state;
    }
    string getStatus(){
        return status;
    }
    int getID(){
        return id;
    }
    Restaurant*getRestaurant(){
        return res;
    }
    double getTotal(){
        return total;
    }
    vector<menuList*>getMenu(){
        return menu;
    }
    User*getUser(){
        return user;
    }
    
};

class orderManager{
    vector<Order*>orders;
    int idGen;
    map<User*,vector<Order*>>orderHistory;
  //  vector<Order*>orderes;
    //singelton class
    orderManager(){idGen=0;}
    static orderManager*instance;
    static mutex mtx;
    
    orderManager(const orderManager&)=delete;
    orderManager &operator=(const orderManager&)=delete;
    
    public:
    
    static orderManager*getInstance(){
        lock_guard<std::mutex>lock(mtx);
        if(instance==NULL){
            instance=new orderManager();
        }
        return instance;
    }
    
    Order*placeOrder(User*user,Restaurant*res,vector<menuList*>items){
        double total=0;
        for(auto &its:items){
            total+=its->getPrice();
        }
        
        Order*o=new Order(++idGen,user,total,res,items);
        orderHistory[user].push_back(o);
        orders.push_back(o);
        return o;
    }
    void updateOrder(int orderId,string status){
        for(auto &o:orders){
            if(o->getID()==orderId){
                o->setStatus(status);
                return;
            }
        }
    }
    string fetchOrderStatus(int orderId){
        for(auto &o:orders){
            if(o->getID()==orderId){
                return o->getStatus();
            }
        }
        return "Order Not found";
    }
    vector<Order*>getUserOrders(User*u){
        return orderHistory[u];
    }
    
};
orderManager* orderManager::instance=NULL;
mutex orderManager::mtx;

int main()
{
    
    //start with main function 
    menuList*m1=new menuList(210,"Chatpatta Momos",139);
    menuList*m2=new menuList(220,"Vada Pav",65);
    menuList*m6=new menuList(222,"Cheese Momos",199);
    
    menuList*m5=new menuList(10,"Garlic Bread",145);
    menuList*m3=new menuList(12,"Pizza",250);
    
    menuList*m4=new menuList(102,"Biriyani",289);
    
    Restaurant*momosCentre=new Restaurant(1,"LolliMomos","Bhopal",{m1,m2});

    Restaurant*biriyaniCentre=new Restaurant(2,"Bikkane Biriyani","Bhopal",{m4});
    
    Restaurant*fastFoodCentre=new Restaurant(3,"Dominos","Delhi",{m3,m5});
    
    
    restaurantManager*resMan=restaurantManager::getInstance();
    
    resMan->addRestaurant(momosCentre);
    resMan->addRestaurant(biriyaniCentre);
    resMan->addRestaurant(fastFoodCentre);
    
    Cart*c1=new Cart(1,"LolliMomos");
    c1->addToitem(m1);
    c1->addToitem(m6);
    vector<menuList*>items=c1->getItems();
    
    for(auto &m:items){
        cout<<"id= "<<m->getID()<<" item name is "<<m->getName()<<" and price is "<<m->getPrice()<<endl;
    }
    
    
    
    User*u1=new User(1,"Srini S","9923847173","Bhopal",c1);
    
    //now order and order manager will come into the picture
    
    orderManager*om=orderManager::getInstance();
    Order*o1=om->placeOrder(u1,momosCentre,c1->getItems());
    
    cout << "Order Placed: ID=" << o1->getID()<< " Total=" << o1->getTotal()
         << " Status=" << o1->getStatus() << endl;

    om->updateOrder(o1->getID(),"in Delivery");
    cout<<"updated order status "<<om->fetchOrderStatus(o1->getID())<<endl;   
    
    
    
    
}