#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;

class ToDo
{
    int id;
    string name;
    bool completed = false;

public:
    ToDo(string curr_name, int curr_id)
    {
        id = curr_id;
        name = curr_name;
        completed = false;
    }
    void complete()
    {
        completed = true;
    }
    string getname() const
    {
        return name;
    }
    bool isdone() const
    {
        return completed;
    }
    int getid() const
    {
        return id;
    }
    void details() const
    {
        cout << "ID: " << id
             << " | Task: " << name
             << " | Status: " << (completed ? "Done" : "Pending") << endl;
    }
};

void saveTodos(const vector<ToDo> &todos)
{
    ofstream file("todos.txt");

    for (const auto &t : todos)
    {
        file << t.getid() << "|"
             << t.getname() << "|"
             << t.isdone() << endl;
    }

    file.close();
}

int loadTodos(vector<ToDo> &todos)
{
    ifstream file("todos.txt");
    string line;
    int maxID = 0;

    while (getline(file, line))
    {
        stringstream ss(line);
        string idstr, name, donestr;

        getline(ss, idstr, '|');
        getline(ss, name, '|');
        getline(ss, donestr);

        int id = stoi(idstr);
        bool done = stoi(donestr);

        ToDo t(name, id);
        if (done)
            t.complete();

        todos.push_back(t);
        maxID = max(maxID, id);
    }

    file.close();
    return maxID;
}

int main()
{
    vector<ToDo> todos;
    int choice;
    int temp_id = loadTodos(todos) + 1;
    do
    {
        cout << "1. Add a Task in you ToDo List" << endl;
        cout << "2. View your ToDo List" << endl;
        cout << "3. Mark as Done" << endl;
        cout << "4. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            string task;
            cout << "Enter the ToDo name: ";
            cin.ignore();
            getline(cin, task);

            ToDo t(task, temp_id);

            todos.push_back(t);
            saveTodos(todos);
            temp_id++;
            break;
        }
        case 2:
            if (todos.empty())
            {
                cout << "No ToDos in the list currently to display" << endl;
            }
            for (auto &s : todos)
            {
                s.details();
            }
            break;
        case 3:
        {
            int curr_id;

            cout << "Enter the id of completed ToDo: ";
            cin >> curr_id;

            bool found = false;
            for (int i = 0; i < todos.size(); i++)
            {
                if (todos[i].getid() == curr_id)
                {
                    todos[i].complete();
                    saveTodos(todos);
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                cout << "No ToDo exists with this ID" << endl;
            }
            break;
        }
        case 4:
            cout << "Exiting from program" << endl;
            break;
        default:
            cout << "Wrong Choice, try again!" << endl;
            break;
        }
    } while (choice != 4);

    return 0;
}