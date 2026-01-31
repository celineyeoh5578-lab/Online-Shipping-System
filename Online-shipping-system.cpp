#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <vector>
#include <iomanip>
#include <sstream>

using namespace std;

class Shipment;

// Validation
bool checkYear(int y){
    return (y%400==0 || (y%100!=0 && y%4==0));
}

//https://www.tutorialspoint.com/what-is-the-use-of-cin-ignore-in-cplusplus
//https://stackoverflow.com/questions/63121482/validating-integer-input-using-booleans
bool validDouble(double& input){
    if(cin.fail()){
        cin.clear();
        cin.ignore(1000,'\n');
        return false;
    }
    return true;
}

bool validInt(int& input){
    if(cin.fail()){
        cin.clear();
        cin.ignore(1000,'\n');
        return false;
    }
    return true;
}

bool isValidDay(int year,int month,int day){
    int daysInMonth[]={ 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if(month==2 && checkYear(year))
        daysInMonth[1]=29;

    return day > 0 && day <= daysInMonth[month - 1];
}


// Menus
void sizeReference(string type){
    cout<<"\nDimension Size Guide"<<endl;
    cout<<"If you are not sure with the size, you may refer to below details."<<endl;
    cout<<"- A4 Envelope: 32*24*1 cm"<<endl;
    cout<<"- Book: 23*14*4 cm"<<endl;
    cout<<"- Shoe Box: 35*20*15 cm"<<endl;
    cout<<"- Moving Box: 75*35*35 cm\n"<<endl;

    if(type=="Business"){
        cout<<"- Pallet: 110*110 cm"<<endl;
        cout<<"- Cargo: 230*230*590 cm\n"<<endl;
    }
}

void PackagingListMenu(){
    cout<<"\nPackaging List"<<endl<<endl;
    cout<<"   Type                  Size(cm)   "<<endl;
    cout<<"1. Box 1 - Shoe Box      33.7*18.2*8.1"<<endl;
    cout<<"2. Box 2                 33.7*32.2*9.2"<<endl;
    cout<<"3. Box 3 - Jumbo Small   34.0*33.0*35.0"<<endl;
    cout<<"4. Box 4                 48.1*40.4*38.9"<<endl;
    cout<<"5. Box 5 - Jumbo Large   55.0*45.0*41.0"<<endl;
    cout<<"6. Large Flyer           48.0*38.0*1.0"<<endl;
    cout<<"7. Standard Flyer        40.0*30.0*1.0"<<endl;
    cout<<"8. Tube(Large)           97.6*17.6*15.2"<<endl;
    cout<<"9. Your Own Package      Customize"<<endl<<endl;
    cout<<"Enter your choice:";
}

int PickupMenu(){
    int choice;
    cout<<"\nHow do you want to provide your shipment?"<<endl;
    cout<<"1. Schedule a courier pickup"<<endl;
    cout<<"2. I do not need a pickup"<<endl;
    cout<<"3. Drop off at our service point"<<endl;
    cout<<"Enter your choice: ";
    cin>>choice;

    while(!validInt(choice) || choice<1 || choice>3){
        cout<<"Invalid choice.\nEnter your choice: ";
        cin>>choice;
    }
    return choice;
}
//https://www.geeksforgeeks.org/stringnpos-in-c-with-examples/
string formatDate(int d,int m,int y){
        stringstream ss;
        ss<<(d<10?"0":"")<<d<<"-"<<(m<10?"0":"")<<m<<"-"<<y;
        return ss.str();
}

string formatDimension(double l,double w,double h){
    stringstream ss;
    ss<<l<<" x "<<w<<" x "<<h<<" cm";
    return ss.str();
}

struct Date {
    int day;
    int month;
    int year;
};

Date generateDate(int day, int month, int year, int skip) {
    int daysInMonth;
    int newMonth=month;
    int newYear=year;
    int newDay=day+skip;

    if(month==2)
        daysInMonth=(checkYear(year))?29:28;
    else if(month==4||month==6||month==9||month==11)
        daysInMonth=30;
    else
        daysInMonth=31;

    if(newDay>daysInMonth){
        newDay-=daysInMonth;
        newMonth++;
        if(newMonth>12){
            newMonth=1;
            newYear++;
        }
    }
    return {newDay, newMonth, newYear};
}

// Classes
class Person{
protected:
    string firstName;
    string lastName;
    string fullName;
    string company;
    string address;
    string email;
    string country;
    string state;
    string type;
    string postcode;
    string contact;
    void generateFullName(){
        fullName=firstName+" "+lastName;
    }
    bool isValidEmail(string e){
        return e.find('@')!=string::npos && e.find('.')!=string::npos;
    }

public:
    Person()=default;
    Person(string fn,string ln,string com,string add,string c,string p,string e,string t,string ctry,string s){
        firstName=fn;
        lastName=ln;
        generateFullName();
        company=com;
        address=add;
        contact=c;
        postcode=p;
        email=e;
        type=t;
        country=ctry;
        state=s;
    }
    void setFirstName(string fn){
        firstName=fn;
        generateFullName();
    }
    void setLastName(string ln){
        lastName=ln;
        generateFullName();
    }
    void setAddress(string add){
        address=add;
    }
    void setCompany(string com){
        company=com;
    }
    void setContact(string c){
        contact=c;
    }
    void setPostcode(string p){
        postcode=p;
    }
    //https://www.w3schools.com/cpp/cpp_exceptions.asp
    void setEmail(string e){
        if(isValidEmail(e))
            email=e;
        else
            throw invalid_argument("Invalid email address.");
    }
    void setState(string s){
        state=s;
    }
    void setType(string t){
        type=t;
    }
    void setCountry(string ctry){
        country=ctry;
    }
    string getName(){
        return fullName;
    }
    string getAddress(){
        return address;
    }
    string getCompany(){
        return company;
    }
    string getContact(){
        return contact;
    }
    string getPostcode(){
        return postcode;
    }
    string getEmail(){
        return email;
    }
    string getState(){
        return state;
    }
    string getType(){
        return type;
    }
    string getCountry(){
        return country;
    }

    virtual void Display() {
        cout<<"Name           : "<<getName()<<endl;
        cout<<"Type           : "<<getType()<<endl;
        cout<<"Company        : "<<getCompany()<<endl;
        cout<<"Country        : "<<getCountry()<<endl;
        cout<<"Address        : "<<getAddress()<<endl;
        cout<<"Postcode       : "<<getPostcode()<<endl;
        cout<<"State          : "<<getState()<<endl;
        cout<<"Email          : "<<getEmail()<<endl;
        cout<<"Contact Number : "<<getContact()<<endl<<endl;
    }
};

class Sender:public Person{
public:
    Sender()=default;
    Sender(string fn,string ln,string com,string add,string c,string p,string e,string t,string ctry,string s):Person(fn, ln, com, add, c, p, e, t, ctry, s){}
    void Display()  override{
        cout<<"~~ Sender Details "<<endl;
        Person::Display();
    }
};

class Receiver:public Person{
public:
    Receiver()=default;
    Receiver(string fn,string ln,string com,string add,string c,string p,string e,string t,string ctry,string s):Person(fn, ln, com, add, c, p, e, t, ctry, s){}
    //https://www.geeksforgeeks.org/override-keyword-c/
    void Display()  override{
        cout<<"~~ Receiver Details "<<endl;
        Person::Display();
    }
};

class ShipmentDetail{
private:
    int choice1;
    int choice2;
    int quantity;
    long invoice_num;
    double weightPerItem;
    double value;
    string shippingType;
    string purpose;
    string p_origin;
    string description;

    void genType(){
        switch(choice1) {
            case 1: shippingType = "Documents"; break;
            case 2: shippingType = "Packages"; break;
            case 3: shippingType = "Pallets"; break;
            case 4: shippingType = "Cargo"; break;
            case 5: shippingType = "Containers"; break;
            default: shippingType = "Unknown"; break;
        }
    }
    void genPurpose(){
        switch(choice2){
            case 1: purpose = "Gift"; break;
            case 2: purpose = "Commercial"; break;
            case 3: purpose = "Personal, Not for Resale"; break;
            case 4: purpose = "Sample"; break;
            case 5: purpose = "Return"; break;
            case 6: purpose = "Temporary Export"; break;
            default: purpose = "Unknown"; break;
        }
    }

    void genInvNum(){
        srand((unsigned)time(0));
        invoice_num = 10000000 + rand() % 90000000;
    }
public:
    ShipmentDetail()=default;
    ShipmentDetail(int c1,int c2,string desc,int qty,double w,double v,string org){
        choice1=c1;
        choice2=c2;
        genType();
        genPurpose();
        description=desc;
        quantity=qty;
        value=v;
        weightPerItem=w;
        p_origin=org;
        genInvNum();
    }
    void setDesc(string d){
        description=d;
    }
    void setWeightPerItem(double w) {
        weightPerItem = w;
    }
    void setQty(int q){
        quantity=q;
    }
    void setValue(double v){
        value=v;
    }
    void setOrigin(string org){
        p_origin=org;
    }
    void setC1(int a){
        choice1=a;
        genType();
    }
    void setC2(int b){
        genPurpose();
        choice2=b;
    }
    string getDesc(){
        return description;
    }
    int getQuantity(){
        return quantity;
    }
    double getValue(){
        return value;
    }
    string getOrigin(){
        return p_origin;
    }
    string getShippingType(){
        return shippingType;
    }
    string getPurpose(){
        return purpose;
    }
    double getWeightPerItem(){
        return weightPerItem;
    }
    long getInvNum(){
        genInvNum();
        return invoice_num;
    }
    void display() const {
    cout << "\n~~ Shipment Details" << endl;
    cout << "Invoice Number      : " << invoice_num << endl;
    cout << "Shipping Type       : " << shippingType << endl;
    cout << "Purpose             : " << purpose << endl;
    cout << "Product Description : " << description << endl;
    cout << "Quantity            : " << quantity << endl;
    cout << "Weight per Item     : " << weightPerItem << " kg" << endl;
    cout << "Value               : RM " << (value*quantity) << endl;
    cout << "Product Origin      : " << p_origin <<endl<<endl;
    }
};

class Packaging {
private:
    int quantity;
    double weight;
    double length;
    double width;
    double height;
    string packageDimension;

public:
    Packaging()=default;
    Packaging(int q, double w, double l, double wd, double h) {
        quantity=q;
        weight=w;
        length=l;
        width=wd;
        height=h;
        packageDimension=formatDimension(l,wd,h);
    }
    void setDimension(double l,double wd,double h){
            length=l;
            width=wd;
            height=h;
            packageDimension=formatDimension(l,wd,h);
        }
    void DisplayPackage() {
        cout<<"Quantity   : "<<getQuantity()<<endl;
        cout<<"Weight     : "<<getWeight()<<" kg"<<endl;
        cout<<"Dimension  : "<<getDimension()<<endl<<endl;
    }

    // Getter and setter
    void setQuantity(int q) {
        quantity = q;
    }
    void setWeight(double w) {
        weight = w;
    }
    int getQuantity(){
        return quantity;
    }
    double getWeight(){
        return weight;
    }
    double getLength(){
        return length;
    }
    double getWidth(){
        return width;
    }
    double getHeight(){
        return height;
    }
    string getDimension(){
        return packageDimension;
    }
};

class PickUp{
private:
    int earlyTime;
    int lateTime;
    string place;
    string instruction;
public:
    PickUp(){
        earlyTime=0;
        lateTime=0;
        place="N/A";
        instruction="N/A";
    }
    PickUp(int a,int b,string p,string in){
        earlyTime=a;
        lateTime=b;
        place=p;
        instruction=in;
    }
    double totalWeight(vector<Packaging>& vr1){
        double totalWeight=0.0;
        for(int i=0;i<vr1.size();i++)
            totalWeight+=vr1[i].getWeight();
        return totalWeight;
    }
    void displayPickupDetails(vector<Packaging>& vr1){
        cout<<"~~ Pick Up Services Details"<<endl;
        if(earlyTime==0 && lateTime==0){
            cout<<"No Pickup Service Needed."<<endl;

        }
        else{
            cout<<"Pickup Time   : "<<earlyTime<<" - "<<lateTime<<endl;
            cout<<"Total weight  : "<<totalWeight(vr1)<<endl;
            cout<<"Place         : "<<place<<endl;
            cout<<"Instruction   : "<<instruction<<endl;
        }
    }
    void setEtime(int a){
        earlyTime=a;
    }
    void setLtime(int b){
        lateTime=b;
    }
    void setPlace(string p){
        place=p;
    }
    void setInstruction(string in){
        instruction=in;
    }
    int getEarlyTime(){
        return earlyTime;
    }
    int getLateTime(){
        return lateTime;
    }
    string getPlace(){
        return place;
    }
    string getIns(){
        return instruction;
    }
};

class Payment {
private:
    int cvc;
    string SST;
    string BRN;
    string taxNum;
    string ic;
    string bank;
    string cardNum;
    string expiryMonth;
public:
    Payment()=default;
    void business(string s,string b,string tax){
        SST=s;
        BRN=b;
        taxNum=tax;
    }
    void privatePerson(string id){
        ic=id;
    }
    void displayBusinessDetails(){
        cout<<"SST Registration Number      : "<<SST<<endl;
        cout<<"Business Registration Number : "<<BRN<<endl;
        cout<<"Tax Identification Number    : "<<taxNum<<endl;
    }
    void displayPrivateDetails(){
        cout<<"NRIC: "<<ic<<endl;
    }

    void setCardDetails(string bn,string cn,int c,string em){
        bank=bn;
        cardNum=cn;
        cvc=c;
        expiryMonth=em;
    }
    void displayCardDetails(){
        cout<<"Bank Name    : "<<bank<<endl;
        cout<<"Card Number  : "<<cardNum<<endl;
        cout<<"CVC          : "<<cvc<<endl;
        cout<<"Expiry Month : "<<expiryMonth<<endl;
    }
};

class ShippingCost {
private:
    double ratePerKg;
    double handlingFees;
    double fuelSurcharge;
    double baseCost;
    double volWeight;
    double weight;
    double length;
    double width;
    double height;
    bool addGoGreen;
    bool addInsurance;
    bool addSignature;
    double chargeableWeight;
    double insuranceCost;
    double goGreenCost;
    double signatureCost;
    double totalCost;
public:
    ShippingCost(){
        ratePerKg = 25.0;
        handlingFees = 200.0;
        volWeight = 0.0;
        insuranceCost = 0.0;
        goGreenCost = 0.0;
        signatureCost = 0.0;
        totalCost = 0.0;
        addGoGreen = false;
        addInsurance = false;
        addSignature = false;
    }
    void setPackageDetails(double w, double l, double wd, double h) {
        weight = w;
        length = l;
        width = wd;
        height = h;
    }
    void setAddOns(bool green, bool insu, bool sign) {
        addGoGreen = green;
        addInsurance = insu;
        addSignature = sign;
    }

    void calculateCosts() {
        // Volumetric Weight
        volWeight = (length * width * height) / 6000.0;
        chargeableWeight=(weight > volWeight) ? weight : volWeight;

        baseCost = chargeableWeight * ratePerKg;
        fuelSurcharge = (15.0 / 100.0) * baseCost;

        insuranceCost = addInsurance ? max((3.0/100.0)*baseCost,25.0):0.0;
        goGreenCost = addGoGreen ? 10.00 : 0.0;
        signatureCost = addSignature ? 15.00 : 0.0;

        totalCost = baseCost + fuelSurcharge + handlingFees + goGreenCost + insuranceCost + signatureCost;
    }

    void calcForShipment(Shipment& sm);

    void displayCosts() {
        cout << "\n~~ Air Freight Cost Calculation\n";

        cout << fixed << setprecision(2);
        cout << "Actual Weight (kg)      : " << weight << endl;
        cout << "Volumetric weight (kg)  : " << volWeight << endl;
        cout << "Chargeable weight (kg)  : " << (weight > volWeight ? weight : volWeight) << endl <<endl;
        cout << "Base cost (RM)          : " << baseCost << endl;
        cout << "Fuel Surcharge (RM)     : " << fuelSurcharge << endl;
        cout << "Handling Fee (RM)       : " << handlingFees << endl;
        cout << "GoGreen Plus (RM)       : " << goGreenCost << endl;
        cout << "Insurance cost (RM)     : " << insuranceCost << endl;
        cout << "Signature cost (RM)     : " << signatureCost << endl;
        cout << "------------------------------------" << endl;
        cout << "Total cost (RM)         : " << totalCost << endl;
    }
};

class Shipment{
private:
    Sender sender;
    Receiver receiver;
    ShipmentDetail shipmentDetail;
    vector<Packaging> packages;
    PickUp pickup;
    Payment *payment;
    ShippingCost *cost;

    string origin;
    string destination;
    double weight;
    double length;
    double width;
    double height;
    string dimension;
    int shipDay;
    int shipMonth;
    int shipYear;
    string shipDate;
    string deliDate;
    string pickupDate;

    void generateDimension(){
        dimension=formatDimension(length,width,height);
    }
    void generateShipDate(){
        shipDate=formatDate(shipDay,shipMonth,shipYear);
    }
    void generatePickupDate(){
        Date date = generateDate(shipDay, shipMonth, shipYear, 1);
        pickupDate = formatDate(date.day, date.month, date.year);
    }
    void generateDeliDate(){
        Date pickup = generateDate(shipDay, shipMonth, shipYear, 1);
        Date delivery = generateDate(pickup.day, pickup.month, pickup.year, 3);
        deliDate = formatDate(delivery.day, delivery.month, delivery.year);
    }
public:
    Shipment(){
        payment=nullptr;
        cost=nullptr;
    };
    void addPackage(Packaging package){
        packages.push_back(package);
    }
    vector<Packaging> getPackages(){
        return packages;
    }
    void displayPickUpDet(){
        pickup.displayPickupDetails(packages);
    }
    ShipmentDetail getShipmentDetail(){
        return shipmentDetail;
    }
    void displayDetails(){
        sender.Display();
        receiver.Display();
        cout<<"~~ Shipment"<<endl;
        cout<<"Origin        : "<<getOrigin()<<endl;
        cout<<"Destination   : "<<getDestination()<<endl;
        cout<<"Weight        : "<<getWeight()<<" kg"<<endl;
        cout<<"Dimension     : "<<getDimension()<<endl;
        displayAllDates();
        shipmentDetail.display();

        cout<<"~~ Packages List"<<endl;
        for(int i=0;i<packages.size();i++){
            cout<<"Package "<<(i+1)<<endl;
            packages[i].DisplayPackage();
        }

        // PickUp
        displayPickUpDet();

        // Shipping Cost
        if(cost)
            cost->displayCosts();

        // Payment
        if(payment){
            cout<<"\n~~ Payment Details "<<endl;
            payment->displayCardDetails();
            cout<<"Payment Status: Success"<<endl;
        }

    }

    // Setter and Getter
    void setSender(Sender s){
        sender=s;
    }
    void setReceiver(Receiver r){
        receiver=r;
    }
    void setShipmentDetails(ShipmentDetail sd){
        shipmentDetail=sd;
    }
    void setPickupDetails(PickUp pk){
        pickup=pk;
    }
    void setPayment(Payment* py){
        payment=py;
    }
    void setSC(ShippingCost *sc){
        cost=sc;
    }
    void setPlace(string o,string d){
        origin=o;
        destination=d;
    }
    void setWeight(double w){
        weight=w;
    }
    void setDimension(double l,double wid,double h){
        length=l;
        width=wid;
        height=h;
    }
    void setShipDate(int d,int m,int y){
        shipDay=d;
        shipMonth=m;
        shipYear=y;
    }
    string getOrigin(){
        return origin;
    }
    string getDestination(){
        return destination;
    }
    double getWeight(){
        return weight;
    }
    double getLength(){
        return length;
    }
    double getWidth(){
        return width;
    }
    double getHeight(){
        return height;
    }
    string getDimension(){
        generateDimension();
        return dimension;
    }
    string getShipDate(){
        generateShipDate();
        return shipDate;
    }
    string getDeliveryDate(){
        generateDeliDate();
        return deliDate;
    }
    string getPickupDate(){
        generatePickupDate();
        return pickupDate;
    }
    void displayAllDates(){
        cout<<"Shipping Date : "<<getShipDate()<<endl;
        cout<<"Pickup Date   : "<<getPickupDate()<<endl;
        cout<<"Delivery Date : "<<getDeliveryDate()<<endl;
    }
};

void ShippingCost::calcForShipment(Shipment& sm){
    vector<Packaging> pk=sm.getPackages();
    for(int i=0;i<pk.size();i++){
        weight+=pk[i].getWeight();
    }
    calculateCosts();
}

void printBorder(){
    cout<<endl;
    cout<<"---------------------------------------------------------------------------"<<endl<<endl;
}

int main()
{
    int typeChoice,day,month,year,choice1,choice2,qty,choice9,choice3;
    int pickUpChoice,approve=0,cvc;
    char next;
    double weight,width,length,height,value,w;
    string origin,destination,fn,ln,t,com,ctry,add,p,s,e,c;
    string desc,org,SST,BRN,taxNum,ic,bank,cardNum,expiryMonth;
    int goGreen, insurance, signature;

    cout<<"Welcome to  Aseana Parcels!!\n"<<endl;
    cout<<"Courier service to 15 countries in Asia which include Singapore, \n";
    cout<<"Thailand, Indonesia, Brunei, Vietnam, Laos, Cambodia, Philippines, Myanmar, \n";
    cout<<"India, China, Bangladesh, Nepal, Sri Lanka, Maldives.\n"<<endl;
    cout<<"We can ship documents, parcels, pallets, cargo, containers.\n"<<endl;
    cout<<"Reasonable Price, Professional Service, fastest speed, and Safety Shipment."<<endl;
    Sender s1;
    Shipment sm;

    //Determine type
    printBorder();
    cout<<"- Book a shipment -\n"<<endl;
    cout<<"Please enter the below details\n"<<endl;
    do{
        string type;
        cout<<"I am shipping as a..."<<endl;
        cout<<"1. Private Person"<<endl;
        cout<<"2. Business"<<endl;
        cin>>typeChoice;

        switch(typeChoice){
        case 1:
            type="Private";
            break;
        case 2:
            type="Business";
            break;
        default:
            cout<<"Please enter a valid choice.\n"<<endl;
            break;
        }
        s1.setType(type);
    }while(typeChoice!=1 && typeChoice!=2);


    cout<<"\nOrigin      : ";
    cin>>origin;
    cout<<"Destination : ";
    cin>>destination;
    sm.setPlace(origin,destination);

    cout<<endl;
    if(s1.getType()=="Private"){
        do{
            cout<<"Weight(kg)  : ";
            cin>>weight;
            if(weight>70)
                cout<<"Please enter a weight up to 70kg."<<endl;
        }while(weight>70);

        sizeReference(s1.getType());
        do{
            cout<<"Width(cm)   : ";
            cin>>width;
            if(width>80 || width<=0)
                cout<<"Please enter a width up to 80cm."<<endl;
        }while(width>80 || width<=0);
        do{
            cout<<"Length(cm)  : ";
            cin>>length;
            if(length>80 || length<=0)
                cout<<"Please enter a width up to 120cm."<<endl;
        }while(length>80 || length<=0);
        do{
            cout<<"Height(cm)  : ";
            cin>>height;
            if(height>80 || height<=0)
                cout<<"Please enter a width up to 80cm."<<endl;
        }while(height>80 || height<=0);

        sm.setWeight(weight);
        sm.setDimension(length,width,height);
    }
    else{
        do{
            cout<<"Weight(kg)  : ";
            cin>>weight;
            if(weight>150)
                cout<<"Please enter a weight up to 70kg."<<endl;
        }while(weight>150);

        sizeReference(s1.getType());
        do{
            cout<<"Width(cm)   : ";
            cin>>width;
            if(width>250 || width<=0)
                cout<<"Please enter a width up to 80cm."<<endl;
        }while(width>250  || width<=0);
        do{
            cout<<"Length(cm)  : ";
            cin>>length;
            if(length>600 || length<=0)
                cout<<"Please enter a width up to 120cm."<<endl;
        }while(length>600  || length<=0);
        do{
            cout<<"Height(cm)  : ";
            cin>>height;
            if(height>250 || height<=0)
                cout<<"Please enter a width up to 80cm."<<endl;
        }while(height>250 || height<=0);

        sm.setWeight(weight);
        sm.setDimension(length,width,height);
    }

    // Shipment Date, Pick up Date, Delivery Date
    cout<<"\nShipment Date"<<endl;

    //Year
    cout<<"Year               : ";
    cin>>year;
    while(year<=2023){
        cout<<"Invalid input. Please reenter: ";
        cin>>year;
    }

    //Month
    cout<<"Month (in numbers) : ";
    cin>>month;
    while(month<=0 || month>12){
        cout<<"Invalid input. Please reenter: ";
        cin>>month;
    }

    // Day

    cout<<"Day                : ";
    cin>>day;
    while(!isValidDay(year,month,day)){
        cout<<"Invalid input. Please reenter: ";
        cin>>day;
    }

    sm.setShipDate(day,month,year);
    cout<<"\nEstimated Pick Up Date: "<<sm.getPickupDate()<<endl; //add function later
    cout<<"Estimated delivery Date: "<<sm.getDeliveryDate()<<endl; //add function later

    // Rough Quotation for Shipping Cost
    printBorder();
    cout<<"- Shipping Gross Cost Summary -\n"<<endl;
    ShippingCost sc;
    sm.setSC(&sc);
    sc.setPackageDetails(weight,length,width,height);
    cout<<"\nOptional Services (Enter 1 for yes, 0 for no)"<<endl;
    cout<<"\nDo you want add on GoGreen Plus? : ";
    cin>>goGreen;
    while(!validInt(goGreen)||(goGreen!=1 && goGreen!=0)){
        cout<<"Invalid input. Please reenter: ";
        cin>>goGreen;
    }
    cout<<"Do you want add on Insurance?: ";
    cin>>insurance;
    while(!validInt(insurance)||(insurance!=1 && insurance!=0)){
        cout<<"Invalid input. Please reenter: ";
        cin>>insurance;
    }
    cout<<"Do you want add on signature service (RM 15)? : ";
    cin>>signature;
    while(!validInt(signature)||(signature!=1 && signature!=0)){
        cout<<"Invalid input. Please reenter: ";
        cin>>signature;
    }

    sc.setAddOns(goGreen, insurance, signature);
    sc.calcForShipment(sm);
    sc.displayCosts();


    cout<<"\nContinue or Exit? (1 for Yes, 0 for Exit):";
    cin>>choice3;
    while(!validInt(choice3)||(choice3!=1 && choice3!=0)){
        cout<<"Invalid Input. Please reenter: ";
        cin>>choice3;
    }
    if(choice3==0){
        cout<<"Exiting..."<<endl;
        exit(0);
    }

    cout<<"Proceeding..."<<endl;


    // Sender Details
    printBorder();
    cout<<"- Sender Details -\n"<<endl;
    cout<<"First Name                      : ";
    cin>>fn;
    cout<<"Last Name                       : ";
    cin>>ln;
    cout<<"Company (If private, enter N/A) : ";
    cin.ignore(); // Ignore leftover newline character from previous input
    getline(cin, com);
    cout<<"Country                         : ";
    getline(cin, ctry);
    cout<<"Address                         : ";
    getline(cin, add);
    cout<<"Postcode                        : ";
    cin >> p;
    cin.ignore();
    cout<<"State                           : ";
    getline(cin, s);
    cout<<"Email                           : ";
    cin>>e;
    cout<<"Contact Number                  : ";
    cin>>c;

    s1.setFirstName(fn);
    s1.setLastName(ln);
    s1.setCompany(com);
    s1.setAddress(add);
    s1.setContact(c);
    s1.setPostcode(p);
    s1.setEmail(e);
    s1.setCountry(ctry);
    s1.setState(s);
    sm.setSender(s1);

    //Receiver Details
    printBorder();
    cout<<" - Receiver Details -\n"<<endl;
    cout<<"First Name                      : ";
    cin>>fn;
    cout<<"Last Name                       : ";
    cin>>ln;
    cout<<"Type (Private/Business)         : ";
    cin>>t;
    cout<<"Company (If private, enter N/A) : ";
    cin.ignore();
    getline(cin, com);
    cout<<"Country                         : ";
    getline(cin, ctry);
    cout<<"Address                         : ";
    getline(cin, add);
    cout<<"Postcode                        : ";
    cin >> p;
    cin.ignore();
    cout<<"State                           : ";
    getline(cin, s);
    cout<<"Email                           : ";
    cin>>e;
    cout<<"Contact Number                  : ";
    cin>>c;

    Receiver r1(fn,ln,com,add,c,p,e,t,ctry,s);
    sm.setReceiver(r1);

    //Shipment Details
    printBorder();
    cout<<"- Shipment Details -\n"<<endl;
    cout<<"What are you shipping?"<<endl;
    cout<<"1. Documents"<<endl;
    cout<<"2. Packages"<<endl;
    cout<<"3. Pallets"<<endl;
    cout<<"4. Cargo"<<endl;
    cout<<"5. Containers"<<endl;

    while(!validInt(choice1)||choice1<1 || choice1>5){
        cout<<"Enter your choice: ";
        cin>>choice1;
    }

    cout<<"\n\nWhat is the purpose of your shipment?"<<endl;
    cout<<"1. Gift"<<endl;
    cout<<"2. Commercial"<<endl;
    cout<<"3. Personal, Not for Resale"<<endl;
    cout<<"4. Sample"<<endl;
    cout<<"5. Return"<<endl;
    cout<<"6. Temporary Export"<<endl;

    while(!validInt(choice2)||choice2<1 || choice2>6){
        cout<<"Enter your choice: ";
        cin>>choice2;
    }

    //Product Details
    cout<<"\n\nProduct Details"<<endl;
    cin.ignore();
    cout<<"Product Description  : ";
    getline(cin,desc);
    cout<<"Quantity             : ";
    cin>>qty;
    cout<<"Value (RM Per Item)  : ";
    cin>>value;
    while(!validDouble(value) || value<=0){
        cout<<"Wrong input. Please enter again: ";
        cin>>value;
    }
    cout<<"Weight (kg Per Item) : ";
    cin>>w;
    while(!validDouble(w) || w<=0){
        cout<<"Wrong input. Please enter again: ";
        cin>>w;
    }
    cin.ignore();
    cout<<"Product Origin       : ";
    getline(cin,org);

    ShipmentDetail sd1(choice1,choice2,desc,qty,w,value,org);
    sd1.display();
    sm.setShipmentDetails(sd1);

    // Package Details
    int numOfPackages;
    printBorder();
    cout<<"- Packages Details -\n"<<endl;
    cout<<"Enter the number of packages: ";
    cin>>numOfPackages;

    for(int i=0;i<numOfPackages;i++){
        Packaging pkg1;
        int q;
        double w,l,wid,h;

        PackagingListMenu();
        int choice;
        cin>>choice;
        while(!validInt(choice) || choice<1 || choice>9){
            cout<<"Invalid choice. Enter again."<<endl;
            cin>>choice;
        }
        cout<<"Quantity   : ";
        cin>>q;
        while(!validInt(q) || q<=0){
            cout << "Quantity must be positive. Please re-enter: ";
            cin >> q;
        }
        pkg1.setQuantity(q);
        cout<<"Weight(kg) : ";
        cin>>w;
        while(!validDouble(w) || w<=0.0){
            cout << "Weight must be positive. Please re-enter: ";
            cin >> w;
        }
        pkg1.setWeight(w);
        switch (choice) {
        case 1: pkg1.setDimension(33.7, 18.2, 8.1); break;
        case 2: pkg1.setDimension(33.7, 32.2, 9.2); break;
        case 3: pkg1.setDimension(34.0, 33.0, 35.0); break;
        case 4: pkg1.setDimension(48.1, 40.4, 38.9); break;
        case 5: pkg1.setDimension(55.0, 45.0, 41.0); break;
        case 6: pkg1.setDimension(48.0, 38.0, 1.0); break;
        case 7: pkg1.setDimension(40.0, 30.0, 1.0); break;
        case 8: pkg1.setDimension(97.6, 17.6, 15.2); break;
        case 9:
            do{
                cout << "Length(cm) : ";
                cin >> l;
                if(!validDouble(l) || l<=0)
                    cout<<"Invalid input."<<endl;
            }while(!validDouble(l) || l<=0);

            do{
                cout << "Width(cm)  : ";
                cin >> wid;
                if(!validDouble(wid) || wid<=0)
                    cout<<"Invalid input."<<endl;
            }while(!validDouble(wid) || wid<=0);

            do{
                cout << "Height(cm) : ";
                cin >> h;
                if(!validDouble(h) || h<=0)
                    cout<<"Invalid input."<<endl;
            }while(!validDouble(h) || h<=0);

            pkg1.setDimension(l,wid,h);

            break;
        }
        sm.addPackage(pkg1);
    }

    // Shipment Date
    printBorder();
    cout<<"- Shipment Dates -"<<endl;
    sm.displayAllDates();
    cout<<"Confirm? (Enter 1 for Yes/0 for No)"<<endl;
    cin>>choice9;

    while(!validInt(choice9)|| (choice9 != 1 && choice9 != 0))
    {
        cout<<"Invalid choice. Please reenter: ";
        cin>>choice9;
    }

    while(choice9==0){
        cout<<"Enter a new shipment date"<<endl;
        cout<<"Year               : ";
        cin>>year;
        while(year<=2023){
            cout<<"Invalid input. Please reenter: ";
            cin>>year;
        }

        //Month
        cout<<"Month (in numbers) : ";
        cin>>month;
        while(month<=0 || month>12){
            cout<<"Invalid input. Please reenter: ";
            cin>>month;
        }

        // Day

        cout<<"Day                : ";
        cin>>day;
        while(!isValidDay(year,month,day)){
            cout<<"Invalid input. Please reenter: ";
            cin>>day;
        }

        sm.setShipDate(day,month,year);
        sm.displayAllDates();
        cout<<"Confirm? (Enter 1 for Yes/0 for No)"<<endl;
        cin>>choice9;
        while(!validInt(choice9)|| (choice9 != 1 && choice9 != 0))
        {
        cout<<"Invalid choice. Please reenter: ";
        cin>>choice9;
        }
    }

    // Shipping Cost
    printBorder();
    cout<<"- Shipping Cost -"<<endl;
    sc.displayCosts();

    // Pick Up Details
    int earlyT,lateT;
    string pickUpPlace,instruction;
    printBorder();
    PickUp pk1;
    cout<<"- Pickup Details -"<<endl;
    pickUpChoice=PickupMenu();
    switch(pickUpChoice){
        case 1:
            cout<<"\nPick Up Time (Available from 1030-1800)"<<endl;
            cout<<"*Please allow at least 60 minutes for our courier to arrive and pick up."<<endl;
            cout<<"\nEnter the time in military time (EX: 8am:0800, 1pm: 1300)"<<endl;

            // get the pickup time
            cout<<"Earliest Time: ";
            cin>>earlyT;
            while(!validInt(earlyT)||earlyT<1030 || earlyT>1700){
                cout<<"Please enter time between 1030 to 1700: "<<endl;
                cin>>earlyT;
            }
            pk1.setEtime(earlyT);

            cout<<"Latest Time: ";
            cin>>lateT;
            while(!validInt(earlyT)||lateT<1130 || lateT>1800 || (lateT-earlyT<100)){
                if(lateT-earlyT<100)
                    cout<<"Latest time must be at least 1 hour later than the earliest time."<<endl;
                else{
                    cout<<"Please enter time between 1130 to 1800: "<<endl;
                    cin>>lateT;
                }
            }
            pk1.setLtime(lateT);

            cout<<"Place for courier pick up the shipment: ";
            cin.ignore();
            getline(cin,pickUpPlace);
            pk1.setPlace(pickUpPlace);

            cout<<"Any Instructions: ";
            getline(cin,instruction);
            pk1.setInstruction(instruction);

            break;

        case 2:
            cout<<"You have chosen no pickup service."<<endl;
            break;

        case 3:
            cout<<"You have chosen to drop off at our service point."<<endl;
            break;
    }

    sm.setPickupDetails(pk1);
    sm.displayPickUpDet();

    //Payment
    Payment pm1;
    printBorder();
    cout<<"- Shipment Cost Summary -"<<endl;
    sc.displayCosts();

    printBorder();
    cout<<"- Billing information -"<<endl<<endl;
    s1.Display();
    if(s1.getType()=="Business"){
        cout<<"SST Registration Number (Ex: W12345678901234)  : ";
        cin>>SST;
        cout<<"Business Registration Number (Ex:202412345678) : ";
        cin>>BRN;
        cout<<"Tax Identification Number (Ex:C1234567890)     : ";
        cin>>taxNum;
        pm1.business(SST,BRN,taxNum);
    }
    else{
        cout<<"NRIC Number (without space or dash sign): ";
        cin>>ic;
        pm1.privatePerson(ic);
    }

    cout<<"\nBilling Information Summary\n"<<endl;
    s1.Display();
    if(s1.getType()=="Business")
        pm1.displayBusinessDetails();
    else
        pm1.displayPrivateDetails();

    cout<<"\nEnter any character to continue"<<endl;
    cin>>next;

    cout<<"\nCard Details"<<endl;
    cout<<"Bank: ";
    cin>>bank;
    cout<<"Card Number (16 digits): ";
    cin>>cardNum;
    cout<<"CVC (3 digits behind the card): ";
    cin>>cvc;
    cout<<"Expiry Month (Ex: YYYY/MM): ";
    cin>>expiryMonth;
    pm1.setCardDetails(bank,cardNum,cvc,expiryMonth);
    sm.setPayment(&pm1);

    cout<<"\nCheck your card details\n";
    pm1.displayCardDetails();
    cout<<"\nEnter any character to continue"<<endl;
    cin>>next;

    do{
        cout<<"\nProcessing...\n"<<endl;
        cout<<"Kindly approve transaction on your device."<<endl;
        cout<<"If done, please enter 1"<<endl;
        cin>>approve;
    }while(!validInt(approve)||approve!=1);

    cout<<"Payment Successful!!\n\n\n"<<endl;

    // Shipping Summary
    printBorder();
    cout<<"- Shipping Summary -"<<endl;
    sm.displayDetails();


    return 0;
}
