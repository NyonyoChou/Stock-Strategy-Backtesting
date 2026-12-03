#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

int main() {
//讀取資料 input file stream
    string filename ;
    cout<<"Enter your file name : " ;
    cin >> filename ;

    ifstream file(filename);
    vector <string> dates ;
    vector <double> prices ;

    string line ;

    //跳過一行
    getline(file, line);
    while (getline(file, line)) {      //取資料

        stringstream ss(line);

        string date;
        string close;

        //逗號前的歸類到date
        getline(ss, date, ',');
        getline(ss, close);

        dates.push_back(date);
        prices.push_back(stod(close));
    }
    //讀完檔案關掉
        file.close();

    //拿出12個月的價格每個月的第一天
    vector<double> monthlyPrices;

    string previousMonth = "" ;   //預設為空的字串

    for (int i = 0; i < dates.size(); i++) {

        string month = dates[i].substr(0, 6);

        if (month != previousMonth) {

            monthlyPrices.push_back(prices[i]);

            previousMonth = month;
        }
    }
/*
for(int i=0 ; i<dates.size() ; i++){
    cout<<dates[i]<<","<<prices[i]<<endl ;
}
for (int i=0 ; i<monthlyPrices.size() ; i++){
    cout<<monthlyPrices[i]<<endl ;
}
*/

    //一次投12萬
    double finalPrice ;
    finalPrice=(120000/monthlyPrices[0])*prices[prices.size()-1] ;
    cout<< "一次投入12萬 : " <<endl ;
    cout<<finalPrice<<endl ;

    //一次投入報酬率
    double lumpReturn ;
    lumpReturn = ((finalPrice-120000)/120000)*100 ;
    cout<<lumpReturn<<"%"<<endl << endl ;

    //每個月投入
    double temporaryStore = 0 ;
    double finalPrice2 ;
    for(int i=0 ; i<monthlyPrices.size() ; i++){
       temporaryStore+=10000/monthlyPrices[i] ;
    }
    finalPrice2=(temporaryStore*prices[prices.size()-1]) ;
    cout<< "每個月投入1萬 : "<<endl ;
    cout<<finalPrice2<<endl ;

    //每月投入報酬率
    double lumpReturn2 ;
    lumpReturn2=((finalPrice2-120000)/120000)*100 ;
    cout<<lumpReturn2<<"%"<<endl <<endl ;

    //每季投入
    double temporaryStore_season = 0 ;
    double finalPrice3 ;
    for(int i=0 ; i<monthlyPrices.size() ; i+=3){
        temporaryStore_season += 30000 / monthlyPrices[i] ;
    }
    finalPrice3 = ( temporaryStore_season*prices [ prices.size()-1 ] ) ;
    cout<< "每季投入3萬: "<<endl ;
    cout << finalPrice3 <<endl ;

    //每季投入報酬率
    double lumpReturn3 ;
    lumpReturn3=(( finalPrice3-120000) / 120000 )*100 ;
    cout << lumpReturn3 << endl<<endl ;

    //每半年投入
    double temporaryStore_halfayear =0 ;
    double finalPrice4 ;
    for(int i =0 ; i<monthlyPrices.size() ; i+=5){
        temporaryStore_halfayear+=60000/monthlyPrices[i] ;
    }
    finalPrice4 = ( temporaryStore_halfayear*prices[ prices.size()-1 ] ) ;
    cout<< "每半年投入6萬 : "<<endl ;
    cout << finalPrice4 << endl ;

    //每半年投入報酬率
    double lumpReturn4 ;
    lumpReturn4=( ( finalPrice4 - 120000 ) / 120000 )*100 ;
    cout << lumpReturn4 << endl<<endl ;


    //ma5移動平均線
    vector<double> ma5(prices.size(), 0);

    for (int i = 4; i < prices.size(); i++) {

        double sum = 0;
        for(int j=i-4 ; j<=i ; j++){
            sum+=prices[ j ] ;
        }

        ma5[i] =sum/5 ;
    }

    //MA20 移動平均線
    vector<double> ma20(prices.size(), 0);
    for (int i = 19; i < prices.size(); i++) {

        double sum = 0;

        for(int j=i-19 ; j<=i ; j++){
            sum+=prices[ j ] ;
        }

        ma20[i] =sum/20 ;
    }

    for (int i = 20; i < prices.size(); i++) {

    //昨天
    double prevMA5 = ma5[i - 1];
    double prevMA20 = ma20[i - 1];

    //今天
    double currentMA5 = ma5[i];
    double currentMA20 = ma20[i];


    if (prevMA5 < prevMA20 && currentMA5 > currentMA20) {

        cout << dates[i] << endl;
        cout << "Price: " << prices[i] << endl;
        cout << "MA5: " << currentMA5 << endl;
        cout << "MA20: " << currentMA20 << endl;
        cout << "Buy Signal" << endl;
        cout << endl;
    }


    if (prevMA5 > prevMA20 && currentMA5 < currentMA20) {

        cout << dates[i] << endl;
        cout << "Price: " << prices[i] << endl;
        cout << "MA5: " << currentMA5 << endl;
        cout << "MA20: " << currentMA20 << endl;
        cout << "Sell Signal" << endl;
        cout << endl;
    }
}
double cash = 120000;
double shares = 0;

bool holding = false;

int buyCount = 0;
int sellCount = 0;


//移動平均 交易策略
    for (int i = 20; i < prices.size(); i++) {

        double prevMA5 = ma5[i - 1];
        double prevMA20 = ma20[i - 1];

        double currentMA5 = ma5[i];
        double currentMA20 = ma20[i];


        // MA5 > MA20
        if (prevMA5 < prevMA20 && currentMA5 > currentMA20 && holding == false) {

            shares = cash / prices[i];
            cash = 0;
            holding = true;
            buyCount++;
            cout << dates[ i ] << "  Bought prices " << prices[ i ] << endl;
        }


        // MA5 < MA20
        else if (prevMA5 > prevMA20 && currentMA5 < currentMA20 && holding == true) {
            cash = shares * prices[i];
            shares = 0;
            holding = false;
            sellCount++;
            cout << dates[i] << "  Sell prices " << prices[i] << endl;
        }
    }

    //FINAL 最終資產
    double maFinal;

    if (holding == true) {
        maFinal = shares * finalPrice ;
    }
    else {
        maFinal = cash ;
    }

    double maReturn = (maFinal - 120000) / 120000 * 100;

    //strategy filled into vector
 vector<string> names = {
        "Lump Sum",
        "Monthly",
        "Quarterly",
        "Half-Year",
        "MA Strategy"
    };

    vector<double> values = {
        finalPrice,finalPrice2,finalPrice3,finalPrice4,maFinal
    };

    vector<double> returns = {
        lumpReturn , lumpReturn2 , lumpReturn3 , lumpReturn4 , maReturn
    };

    //Ranking
    for (int i = 0; i < values.size(); i++) {
        for (int j = i + 1; j < values.size(); j++) {
            if (values[j] > values[i]) {

                swap(values[i], values[j]);
                swap(returns[i], returns[j]);
                swap(names[i], names[j]);
            }
        }
    }

    //輸出結果
cout << fixed << setprecision(2); //取小數到第二位

    cout << endl;

    cout << "===== MA Strategy =====" << endl<<endl ;

    cout << "Buy count: " << buyCount << endl;
    cout << "Sell count: " << sellCount << endl;
    cout << "Final value: " << maFinal << endl;
    cout << "Return rate: " << maReturn << "%" << endl;


    cout << endl;

    cout << "===== Final Ranking =====" << endl;

    cout << endl;


    for (int i = 0; i < names.size(); i++) {

        cout << i + 1 << ". " << names[i] << endl;
        cout << "Final value: " << values[i] << endl;
        cout << "Return rate: " << returns[i] << "%" << endl;
        cout << endl;
    }

    return 0;
}
