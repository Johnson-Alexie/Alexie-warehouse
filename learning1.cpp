#include <iostream>
#include <ctime>
#include <string>
using namespace std;

/*                                  //if 案例 2016.10.24
int main()
{
    int a = 0;
    int b = 0;
    int c = 0;
    cin >> a;
    cin >> b;
    cin >> c;
    if (a > b)
    {
        if (a > c)
        {
            cout << "Ada" << endl;
        }
        else
        {
            cout << "Cda" << endl;
        }
    }
    else if (a < b)
    {
        if (b > c)
        {
            cout << "Bda" << endl;
        }
        else
        {
            cout << "Cda" << endl;
        }
    }
    else
    {
        if (c > a)
        {
            cout << "Cda" << endl;
        }
    }

    return 0;
}
*/

/*                                   //猜数字 案例
int main()
{
srand((unsigned int)time(NULL)); //引入随机数
int a = rand() %100 + 1;
int b = 0;
while (1)
{
cin >> b;
    if (a > b)
    {
        cout << "小了" << endl;
    }
    else if (a < b)
    {
        cout << "大了" << endl;
    }
    else
    {
        cout << "对了" << endl;
        break;
    }
}
return 0;
}
*/

/*                                        //水仙花数
int main()
{
int a = 100;
int b = 0;
int c = 0;
int d = 0;

while (a < 1000)
{
    b = a%10;
    c = a/10%10;
    d = a/100;
    if (a == b*b*b + c*c*c + d*d*d)
    {
        cout << a << endl;

    }
a += 1;
}
return 0;    
}
*/

/*                                         //乘法口诀表for
int main()
{
for (int a = 1;a < 10;a++)
{
    for(int b = 1;b <= a;b++)
    {
        cout << a << "x" << b << "=" << a*b << " ";
    }
cout << endl;
}
return 0;
}
*/

/*                                        //乘法口诀表while
int main()                                 
{
int a = 1;
while(a < 10)
{
    int b = 1;
    while(b <= a)
    {
        cout << a << "x" << b << "=" << a*b << " ";
        b++;
    }
a++;
cout << endl;
}
return 0;
}
*/

/*                                          //元素逆置
int main()
{
int arr[6] = {1,2,3,4,5,6};
int start = 0;
int end = sizeof(arr) / sizeof(arr[0]) -1;

// int temp = arr[start];   //元素替换
// arr[start] = arr[end];
// arr[end] = temp;

while(start < end)
{
int temp = arr[start];   //元素替换
arr[start] = arr[end];
arr[end] = temp;

start++;
end--;
}

for(int a = 0;a < 6;a++)
{
     cout << arr[a] << endl;
}

return 0;
}
*/

/*                                        //冒泡排序
int main()
{
int temp;
int arr[6] = {5,8,1,3,9,2};


for(int num = 0;num < sizeof(arr) / sizeof(arr[0]) -1;num++)       //-1 优化运行速度
{
    for(int a = 0;a < sizeof(arr) / sizeof(arr[0]) -num -1;a++)    //-num 优化运行速度 -1防止越界
    {
        if(arr[a] < arr[a + 1])
        {
            temp = arr[a];
            arr[a] = arr[a + 1];
            arr[a + 1] = temp;
        }
    }
}
for(int b = 0;b < 6;b++)
{
     cout << arr[b] << endl;
}


return 0;
}
*/

/*                                          //函数 案例
int swap(int num1,int num2);


int main()
{
int a = 10;
int b = 20;

cout << swap(a,b) << endl;
}


int swap(int num1,int num2)
{
    int temp = num1;
    num1 = num2;
    num2 = temp;
    return(num1);
}
*/

/*                                        //指针 函数 数组 案例 2026.10.25
void bubble(int * arr,int len)
{
for(int i = 0;i < len - 1;i++)
{
    for(int j = 0;j < len - i -1;j++)
    {
        if(arr[j]  > arr[j +1])
        {
            int temp = arr[j];
            arr[j] = arr[j + 1];
            arr[j + 1] = temp;
        }
    }
}
}

void print(int * arr,int len)
{
for(int v = 0;v < len ;v++)
{
    cout << arr[v]<< endl;
}
}


int main()
{
int arr[10] = {4,3,6,9,1,2,10,8,7,5};
int len = sizeof(arr) / sizeof(arr[0]);

bubble(arr,len);
print(arr,len);

return 0;
}
*/
/*                                          //结构体 函数 案例 2026.10.26

struct students         //学生 结构体
{
    string sname;
    int score;
};

struct teacher          //老师 结构体
{
    string tname;
    students stu[5];
};


void add(teacher tea[],int len)   //赋值函数
{
    string namenum = "ABCDE";
    for(int i = 0;i < len;i++)
    {
        tea[i].tname = "Teacher_";
        tea[i].tname += namenum[i];
        for(int j = 0;j < 5;j++)
        {
            tea[i].stu[j].sname = "Student_";
            tea[i].stu[j].sname += namenum[j];
            tea[i].stu[j].score = rand() %61 + 40;
        }
    }
}

void print(teacher tea[],int len)  //打印函数
{
    for(int i = 0;i < len;i++)
    {
        cout << tea[i].tname << endl;
        for(int j = 0;j < 5;j++)
        {
            cout <<"\t"<< tea[i].stu[j].sname << " " << tea[i].stu[j].score << endl;
        }

    }
}
int main()
{
srand((unsigned int)time(NULL));
teacher tea[3];
int len = sizeof(tea) / sizeof(tea[0]);

add(tea,len);
print(tea,len);

return 0;
}
*/

/*                                       //封装1 
class student
{
public:                  //公共权限

        //属性          //成员属性 成员变量
    string m_name;
    int m_id;

        //行为          //成员函数 成员方法
        //显示
    void show()
    {
        cout << m_name << m_id <<endl;
    }
    void setname(string name)
    {
        m_name = name;
    }
    void setid(int id)
    {
        m_id = id;
    }
};

int main()
{
                //实例化
    student s1;

    s1.setname( "张三");
    s1.setid( 1);

    s1.show();

    student s2;

    s2.m_name = "新";
    s2.m_id = 2;

    s2.show();
}
*/

/*                                          //封装2
class Cube
{
private:
    int m_l = 0;
    int m_h = 0;
    int m_w = 0;


public:
    void setl(int l)
    {
        m_l = l;
    }

    void setw(int w)
    {
        m_w = w;
    }

    void seth(int h)
    {
        m_h = h;
    }

    int calculateS()
    {
        return 2*m_l*m_w + 2*m_l*m_h + 2*m_h*m_w;
    }

    int calculateV()
    {
        return m_h*m_l*m_w;
    }
};


int main()
{
    Cube c1;
    c1.setl(2);
    c1.seth(3),
    c1.setw(4);
    cout << c1.calculateS() << "  " << c1.calculateV();

    Cube c2;

}
*/

/*                                                      //深拷贝
class Person
{
public:
    Person()
    {
        cout << "person的默认构造函数调用" << endl;
    }

    Person(const Person &p)
    {
        cout << "person的拷贝构造函数调用" << endl;
        m_age = p.m_age;
        // m_height = p.m_height;               //浅拷贝地址(带来重复释放堆区的问题)
        m_height = new int(*p.m_height);        //深拷贝
    }

    Person(int age ,int height)
    {
        m_age = age;
        m_height = new int(height);
        cout << "person的有参构造函数调用" << endl;
    }
    ~Person()
    {
        cout << "person的析构函数调用" << endl;
        if(m_height != NULL)
        {
            delete m_height;
            m_height = NULL; 
        }
    }

    int m_age;
    int *m_height;
};

int main()
{
    Person p1 (18 ,5);

    cout << "年龄" << p1.m_age << endl;

    Person p2 (p1);

    cout << "年龄" << p2.m_age << endl;
    cout << "height" << *p2.m_height << endl;
}
*/

/*                                               //初始化列表
class person
{
public:
    person(int a,int b,int c) :m_a(a),m_b(b),m_c(c){}

    int m_a;
    int m_b;
    int m_c;

};

int main()
{
    person p(10,5,6);
    cout << p.m_a << p.m_b << p.m_c << endl;
}
*/

/*                                              //类作类的成员
class phone
{
public:

    phone(string pname)
    {
        p_name = pname;
    }
string p_name;
};

class person
{
public:

person(string name ,string pname) : m_name(name),m_phone(pname){}   //phone m_phone = pname
string m_name;
phone m_phone;
};


int main()
{
    person p("和","三星");
    cout << p.m_name << " " << p.m_phone.p_name << endl;
}
*/

/*                                               //静态成员变量(在编译阶段分配内存)(类内声明，类外初始化)
class person
{
public:
static int m_a;

};

int person::m_a = 100;

int main()
{
    person p;
    cout << p.m_a << endl;
    cout << person::m_a << endl;                //通过类名可以访问
}
*/ 


/*                                               //静态成员函数(只能访问静态成员变量)
class person
{
public:

    static void func()
    {
        m_a = 100;
        cout << "静态成员函数" << m_a << endl;
    }

static int m_a;
};
int person::m_a;

int main()
{
    person p;
    person::func();
}
*/

/*                                                //this指针(指向被调用的成员函数所属的对象)
//解决名称冲突//返回对象本身
class person
{
public:

    person(int age)
    {
        this->age = age;
    }
int age;
    person& add(const person &p)
    {
        age += p.age;

        return *this;
    }
};

int main()
{
    person p1(10);
    person p2(15);
    p2.add(p1.age).add(p1.age).add(p1.age);
    cout << p2.age << endl;
}
*/

/*                                                //空指针访问成员函数(有this指针会出错)
class person
{
public:

void show1()
{
    cout << "show1" << endl;
}

void show2()
{
    if(this == NULL)
    {return ;}
    cout <<"show2" << this->age << endl;
}
int age;
};


int main()
{

    person *p = NULL;
    p->show1();
    p->show2();         //出错 this == NULL
}
*/

/*                                              //常函数
class person
{
public:

void show() const
{
    m_b = 100;
}
int m_a = 10;
mutable int m_b;        //加 mutable 可在常函数中修改
};

int main()
{
    const person p{};
    p.show();
}
*/

/*                                            //友元(访问私密内容)
class Building;
class guy
{
public:

    void visit();
    guy();
    Building * building;
};

class Building
{
    //friend void guy(Building *building);    //全局函数作友元
    //friend class guy;                       //类作友元
    friend void guy::visit();                 //成员函数作友元
public:

    Building(); 
    string m_livingroom;

private:

    string m_bedroom;
};


Building::Building()        //类外写构造函数
{
     m_livingroom = "客厅";
     m_bedroom = "卧室";
}

guy::guy()                  //要放在定义完成的 Building 类后面，否则识别不到building
{
    building = new Building;
}

void guy::visit()
{
    cout << "guy类访问" << building->m_livingroom << endl;
    cout << "guy类访问" << building->m_bedroom << endl;
}


int main ()
{
    guy g1;
    // guy(&b1);
    g1.visit();
    
}
*/

/*                                        // + 运算符重载(对自定义的数据类型进行计算)
class person
{
    public:

    int m_a ;
    int m_b ;

    // person operator+(person &p)     //成员函数重载+运算符
    // {
    //     person temp;
    //     temp.m_a = m_a + p.m_a;
    //     temp.m_b = m_b + p.m_b;
    //     return temp;
    // }
};

person operator+(person &p1,person& p2)     //全局函数重载+运算符
    {
        person temp;
        temp.m_a = p1.m_a + p2.m_a;
        temp.m_b = p1.m_b + p2.m_b;
        return temp;
    }


int main()
{
    person p1;
    p1.m_a = 10;
    p1.m_b = 20;
    person p2;
    p2.m_a = 30;
    p2.m_b = 40;
    //person p3 = p1 + p2;
//成员函数重载运算符本质
    //person p3 = p1.operator+(p2);

//成员函数重载运算符本质
    person p3 = operator+(p1,p2);

cout << p3.m_a << p3.m_b << endl;
}
//也可以person + int
*/ 


/*
class person                                    // << 运算符重载(实现输出自定义数据类型的全部内容)
{
    public:

    int m_a ;
    int m_b ;

};

ostream& operator<<( ostream &cout,person& p)     //全局函数重载<<运算符
    {
        cout << "m_a =" << p.m_a << " " << "m_a =" << p.m_b ;
        return cout;    //链式
    }                               //本质 operator<< (cout , p) 简化 cout << p


int main()
{
    person p1;
    p1.m_a = 10;
    p1.m_b = 20;
    person p2;
    p2.m_a = 30;
    p2.m_b = 40;
    cout << p1 << "hello" << endl;
}
*/

/*                                          // ++ 递增运算符重载(对自定义数据类型进行递增计算)
class MyInteger
{
    friend ostream& operator<<( ostream &cout,MyInteger p);
public:
    MyInteger()
    {
        m_num = 0;
    }

//前置++效果
MyInteger& operator++()     //返回引用为了对同一个数据操作
{
    m_num++;       //++m_num都可以
    return *this;
}

//后置++效果      //先记录结果，再递增，再返回记录的结果
MyInteger operator++(int)     //int 为占位参数
{
    MyInteger temp = *this;
    m_num++;
    return temp;    //局部变量，用值返回
}
    private:
    int m_num ;
};

ostream& operator<<( ostream &cout,MyInteger p) //因为后置++返回的是值，所以传入的 MyInteger 也要是值的类型
    {
        cout << p.m_num ;
        return cout;    //链式
    }


int main()
{
MyInteger myint;
cout << ++myint << endl;
cout << myint << endl;
}
*/

/*                                          // = 赋值运算符重载
//C艹编译器至少给一个类添加4个函数，其4：赋值运算符 operator= 对属性进行值拷贝(会出现浅拷贝的问题)
 class person
 {
public:
    person(int age)
    {
        m_age = new int(age);
    }
    int * m_age;

    ~person()
    {
        if(m_age != NULL)
        {
            delete m_age;
            m_age = NULL;
        }
    }

    person& operator=( person& p)
    {
        if(m_age != NULL)           //先判断是否有属性在堆区，有先释放，再深拷贝。还没有进行拷贝操作，所以没有重复删除的问题
        {
            delete m_age;
            m_age = NULL;
        }
        m_age = new int(*p.m_age);
        return *this;
    }

 };

void test01()
{
    person p1(18);
    person p2(20);
    person p3(20);
    p3 = p2 = p1;
    cout << *p1.m_age << endl;
    cout << *p2.m_age << endl;
    cout << *p3.m_age << endl;
}

int main()
{
    test01();
}
*/

/*                                          //函数调用重载
class Myclass
{
public:

// void operator()(string name)
// {
//     cout << name << endl;
// }

int operator()(int num1,int num2)       //重载形式不定
{
    return num1 + num2;
}
};

int main()
{
    Myclass myclass;
    // myclass("重载");
    int ret = myclass(100,200);     //类似函数调用，称为仿函数
    cout << ret << endl;
    cout << Myclass()(100,100) << endl;     //匿名函数对象
}
*/

/*                                        //继承方式
class A
{
public:
    int m_a;
protected:
    int m_b;
private:
    int m_c;

};


class b : public A          //公共继承 (各权限不变)
{
public:
    void test01()
    {
        m_a = 10;
        m_b = 10;
        m_c = 100;      //私有权限继承下来访问不了
    }
    int m_a = 11;
};

class c : protected A       //保护继承 (公共转为保护)
{
public:
    void test01()
    {
        m_a = 10;
        m_b = 10;
        m_c = 100;
    }

};

class d : private A         //私有继承 (全部权限转为私有权限)
{
public:
    void test01()
    {
        m_a = 10;
        m_b = 10;
        m_c = 100;
    }

};

int main()
{
    b b1;
    c c1;
    d d1;
    b1.m_a = 10;
    b1.m_b = 10;

    c1.m_a = 10; //报错(保护权限类外访问不到)
    c1.m_b = 10;

    d1.m_a = 10;
    d1.m_b = 10;
}
*/

/*                                        //继承中构造和析构顺序
class base
{
public:    
base()
{
    cout << "base构造函数" << endl;
}

~base()
{
    cout << "base析构函数" << endl;
}
};

class son : public base
{
public:    
son()
{
    cout << "son构造函数" << endl;
}

~son()
{
    cout << "son析构函数" << endl;
}
};

int main()
{
    //base b;
    son s;                                  //先调用父类构造函数，再调用子类构造函数
}
*/


/*                                        //继承中同名成员处理
class base
{
public:
base()
{
    m_a = 100;
}
int m_a;

void func()
{
    cout << "base func()调用" << endl;
}

void func(int a)
{
    cout << "base(int a) func()调用" << endl;
}

};

class son : public base
{
public:
son()
{
    m_a = 200;
}
int m_a;

void func()
{
    cout << "son func()调用" << endl;
}
};

//同名成员属性
void test01()
{
    son s1;
    cout << s1.m_a << endl;      //子类
    //如果通过子类对象 访问到父类中的同名成员，需要加作用域
    cout << s1.base::m_a << endl;    //父类
}

//同名成员函数
void test02()
{
    son s2;
    s2.func();
    s2.base::func();
    s2.base::func(10);
}

int main()                   //同名时，子类会隐藏父类中同名成员函数，加作用域
{
    test01();
    test02();
}
*/














