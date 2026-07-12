#include <iostream>
/*该文件用于C++虚函数测试，用以演示多态性 */

/*基类*/
class Base {
public:
    virtual void Test(int x) 
    {
        std::cout << __PRETTY_FUNCTION__ <<" "<< x << std::endl;
    }
};


class A:public Base
{
public:
    void Test(int x) 
    {
        std::cout << __PRETTY_FUNCTION__ <<" "<< x << std::endl;
    }
};


class B:public Base {
public:
    void Test(int x) 
    {
        std::cout << __PRETTY_FUNCTION__ <<" "<< x << std::endl;
  
    }
};

void TestBase(Base& b) 
{
    b.Test(99);
}


/*主函数*/
int main() {
    A a;
    B b;
    TestBase(a);
    TestBase(b);
    return 0;
}