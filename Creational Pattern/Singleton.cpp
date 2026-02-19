#include <iostream>
using namespace std;

class DBConnection
{
private:
    // Private constructor
    DBConnection()
    {
        cout << "DB Connection Created\n";
    }

    // Delete copy constructor & assignment (important!)
    DBConnection(const DBConnection &) = delete;
    DBConnection &operator=(const DBConnection &) = delete;

public:
    // Thread-safe Singleton (C++11+)
    static DBConnection &getInstance()
    {
        static DBConnection instance; // created once
        return instance;
    }

    void connect()
    {
        cout << "Connected to database\n";
    }

    void query(string sql)
    {
        cout << "Executing: " << sql << endl;
    }
};

int main()
{
    DBConnection &db1 = DBConnection::getInstance();
    db1.connect();
    db1.query("SELECT * FROM users");

    DBConnection &db2 = DBConnection::getInstance();

    if (&db1 == &db2)
    {
        cout << "Same instance confirmed\n";
    }
}
