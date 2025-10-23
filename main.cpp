#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>


using namespace std;


string local_file = "D:\\kadiya2025\\mycode\\vscode\\test\\contact_list.csv";

//定义一个类，存放联系人的姓名，电话，邮箱
class Contact
{ 
	public:
	string name;
	string phone;
	string email;
	Contact(string n, string p, string e) :name(n), phone(p), email(e) {}
};

//定义一个vector数组，存放联系人的信息
vector<Contact> contacts;

// 初始化函数：从文件读取联系人信息
void start_init()
{
	ifstream fin(local_file);
	if (!fin.is_open()) return;
	string line;
	while (getline(fin, line)) {
		stringstream ss(line);
		string name, phone, email;
		getline(ss, name, ',');
		getline(ss, phone, ',');
		getline(ss, email, ',');
		contacts.emplace_back(name, phone, email);
	}
	fin.close();
}

// 保存联系人信息到文件
void save_contacts()
{
	ofstream fout(local_file);
	for (const auto& c : contacts) {
		fout << c.name << "," << c.phone << "," << c.email << endl;
	}
	fout.close();
}


//定义一个函数，显示菜单
void start_menu()
{
	cout << endl; // 新增空行
	cout << "===== 命令行通讯录 =====" << endl;
	cout << "1.添加联系人" << endl;
	cout << "2.查看所有联系人" << endl;
	cout << "3.搜索联系人" << endl;
	cout << "4.删除联系人" << endl;
	cout << "5.退出 " << endl;
	cout << "======================" << endl;
	cout << "请选择操作(1-5): ";
}

//定义新增联系人的函数
void add_contact()
{
	cout << endl; // 新增空行
	cout << "请输入联系人的姓名：" << endl;
	string name;
	
	cin.ignore(); 
	getline(cin, name); 

	cout << "请输入联系人的电话：" << endl;
	string phone;
	
	getline(cin, phone); 

	cout << "请输入联系人的邮箱：" << endl;
	string email;
	
	getline(cin, email); 

	contacts.emplace_back(name, phone, email);
	save_contacts();
	cout << endl;
	cout << "联系人添加成功！" << endl;
	cout << endl; // 新增空行
}

//定义显示联系人的函数
void show_contact()
{
	cout << endl; // 新增空行
	//判断是否有联系人
	if (contacts.empty())
	{
		cout << endl;
		cout << "当前没有联系人，请先添加联系人！" << endl;
		cout << endl; // 新增空行
		return;
	}
	cout << "===== 所有联系人 =====" << endl;
	for (size_t i = 0; i < contacts.size(); i++)
	{
		cout << "联系人" << (i + 1) << "："
			<< "姓名：" << contacts[i].name 
			<< "，电话：" << contacts[i].phone 
			<< "，邮箱：" << contacts[i].email << endl;
	}
	cout << endl; // 新增空行
}

//定义搜索联系人的函数
void search_contact()
{
	cout << endl; // 新增空行
	cout << "请输入要搜索的联系人姓名关键字：" << endl;
	string keyword;
	cin.ignore();
	getline(cin, keyword);

	bool found = false;
	cout << endl;
	cout << "===== 搜索结果 =====" << endl;
	for (const auto& contact : contacts)
	{
		if (contact.name.find(keyword) != string::npos)
		{
			cout << "姓名：" << contact.name
				<< "，电话：" << contact.phone
				<< "，邮箱：" << contact.email << endl;
			found = true;
		}
	}
	if (!found)
	{
		cout << "未找到包含关键字 '" << keyword << "' 的联系人！" << endl;
	}
	cout << endl; // 新增空行
}

//定义删除联系人的函数
void delete_contact()
{
	cout << endl; // 新增空行
	cout << "请输入要删除的联系人姓名：" << endl;
	string name;
	cin.ignore();
	getline(cin, name);

	vector<size_t> found_indices;
	for (size_t i = 0; i < contacts.size(); ++i) {
		if (contacts[i].name == name) {
			found_indices.push_back(i);
		}
	}

	if (found_indices.empty()) {
		cout << endl;
		cout << "未找到联系人，删除失败！" << endl;
		cout << endl; // 新增空行
		return;
	}

	if (found_indices.size() == 1) {
		contacts.erase(contacts.begin() + found_indices[0]);
	}
	else {
		cout << endl;
		cout << "找到多个同名联系人，请选择要删除的一个：" << endl;
		for (size_t i = 0; i < found_indices.size(); ++i) {
			size_t real_index = found_indices[i];
			cout << (i + 1) << ". "
				<< "姓名: " << contacts[real_index].name
				<< ", 电话: " << contacts[real_index].phone << endl;
		}
		cout << endl;
		cout << "请输入选择 (1-" << found_indices.size() << "): ";
		int choice;
		cin >> choice;
		if (choice > 0 && choice <= found_indices.size()) {
			contacts.erase(contacts.begin() + found_indices[choice - 1]);
		}
		else {
			cout << endl;
			cout << "无效选择，操作取消。" << endl;
			cout << endl; // 新增空行
			return;
		}
	}

	save_contacts();
	cout << endl;
	cout << "联系人删除成功！" << endl;
	cout << endl; // 新增空行
}

int main() 
{
    start_init(); // 启动时读取联系人信息
    while (1)
	{
		start_menu();//显示功能菜单
		int choice;
		cin >> choice;//输入选择
		
		switch (choice)
		{
		   case 1:
		   {
			   add_contact();
			   break;
		   }
		   case 2:
		   {
			   show_contact();
			   break;
		   }
		   case 3:
		   {
			   search_contact();
			   break;
		   }
		   case 4:
		   {
			   delete_contact();
			   break;
		   }
		   case 5:
		   {
			   cout << endl;
			   cout << "感谢使用！" << endl;
			   return 0;
		   }
		}
	}
}
