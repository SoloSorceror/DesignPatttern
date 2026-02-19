#include <iostream>
#include <unordered_map>
#include <string>
#include <stdexcept>
using namespace std;

class HttpRequest
{
private:
    string url;
    string body;
    unordered_map<string, string> headers;
    string method;

    // Private constructor
    HttpRequest() {}

public:
    // Nested Builder declaration
    class Builder;

    // Optional: print for testing
    void print() const
    {
        cout << "URL: " << url << endl;
        cout << "Method: " << method << endl;
        cout << "Body: " << body << endl;
        cout << "Headers:\n";
        for (auto &h : headers)
        {
            cout << h.first << " : " << h.second << endl;
        }
    }
};

class HttpRequest::Builder
{
private:
    HttpRequest request;

public:
    Builder &url(const string &u)
    {
        request.url = u;
        return *this;
    }

    Builder &method(const string &m)
    {
        request.method = m;
        return *this;
    }

    Builder &header(const string &key, const string &value)
    {
        request.headers[key] = value;
        return *this;
    }

    Builder &body(const string &b)
    {
        request.body = b;
        return *this;
    }

    HttpRequest build()
    {
        if (request.url.empty())
        {
            throw runtime_error("URL Needed");
        }
        return request;
    }
};

int main()
{
    try
    {
        HttpRequest request = HttpRequest::Builder()
                                  .url("https://api.example.com/users")
                                  .method("POST")
                                  .header("Content-Type", "application/json")
                                  .header("Authorization", "Bearer token123")
                                  .body("{\"name\":\"Sanjay\"}")
                                  .build();

        request.print();
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << endl;
    }
}
