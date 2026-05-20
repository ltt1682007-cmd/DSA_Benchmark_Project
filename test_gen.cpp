#include <iostream>
#include <string>
#include <vector>
#include <random>

using namespace std;

string gen_rand_string(int length, mt19937& rng) {
    string s = "";
    uniform_int_distribution<int> dist(0, 25);
    for (int i = 0; i < length; i++) {
        s += (char)('a' + dist(rng));
    }
    return s;
}

void gen_int_test(int test_num) {
    int n = 100000; // Giới hạn bài A
    cout << n << "\n";
    mt19937 rng(12345);

    if (test_num == 1) {

        for (int i = n; i >= 1; i--) {
            cout << i << "\n";
        }
    } 
    else if (test_num == 2) {

        for (int i = 0; i < n; i++) {
            cout << -123456789 << "\n";
        }
    } 
    else if (test_num == 3) {

        for (int i = 0; i < n / 2; i++) {
            cout << 2147483647 << "\n";
            cout << -2147483648 << "\n";
        }
    } 
    else if (test_num == 4) {

        int low = -50000;
        int high = 50000;
        for (int i = 0; i < n / 2; i++) {
            cout << low++ << "\n";
            cout << high-- << "\n";
        }
    } 
    else if (test_num == 5) {

        uniform_int_distribution<long long> dist(-2147483648LL, 2147483647LL);
        for (int i = 0; i < n; i++) {
            cout << dist(rng) << "\n";
        }
    }
}


void gen_strlexi_test(int test_num) {
    int n = 100000; // Giới hạn bài B
    cout << n << "\n";
    mt19937 rng(54321);

    if (test_num == 1) {

        for (int i = 0; i < n; i++) {
            string s = "";
            int val = n - i;
            for (int j = 0; j < 10; j++) {
                s += (char)('z' - (val % 26));
                val /= 26;
            }
            cout << s << "\n";
        }
    } 
    else if (test_num == 2) {

        string prefix(99, 'a');
        for (int i = 0; i < n; i++) {
            cout << prefix << (char)('a' + (i % 26)) << "\n";
        }
    } 
    else if (test_num == 3) {

        string same(50, 'k');
        for (int i = 0; i < n; i++) {
            cout << same << "\n";
        }
    } 
    else if (test_num == 4) {

        for (int i = 0; i < n; i++) {
            cout << gen_rand_string(100, rng) << "\n";
        }
    } 
    else if (test_num == 5) {

        for (int i = 0; i < n; i++) {
            cout << gen_rand_string(10, rng) << "\n";
        }
    }
}

void gen_strlenlexi_test(int test_num) {
    int n = 10000;
    cout << n << "\n";
    mt19937 rng(999);

    if (test_num == 1) {

        for (int i = 0; i < n; i++) {
            int len = 100 - (i % 91); 
            cout << string(len, 'z') << "\n";
        }
    } 
    else if (test_num == 2) {
        for (int i = 0; i < n; i++) {
            string s = "";
            int val = n - i;
            for (int j = 0; j < 10; j++) {
                s += (char)('z' - (val % 26));
                val /= 26;
            }
            cout << string(90, 'z') + s << "\n"; 
        }
    } 
    else if (test_num == 3) {
        int low = 10, high = 100;
        for (int i = 0; i < n / 2; i++) {
            cout << gen_rand_string(low++, rng) << "\n";
            cout << gen_rand_string(high--, rng) << "\n";
            if (low > 100) low = 10;
            if (high < 10) high = 100;
        }
    } 
    else if (test_num == 4) {
        string prefix(90, 'b');
        for (int i = 0; i < n; i++) {
            cout << prefix << gen_rand_string(10, rng) << "\n";
        }
    } 
    else if (test_num == 5) {
        uniform_int_distribution<int> len_dist(10, 100);
        for (int i = 0; i < n; i++) {
            cout << gen_rand_string(len_dist(rng), rng) << "\n";
        }
    }
}

int main(int argc, char* argv[]) {

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (argc != 3) {
        cerr << "Cu phap dung: ./program <int|strlexi|strlenlexi> <1..5>\n";
        return 1;
    }

    string type = argv[1];
    int test_num = stoi(argv[2]);

    if (test_num < 1 || test_num > 5) {
        cerr << "So thu tu test phai tu 1 den 5!\n";
        return 1;
    }

    if (type == "int") {
        gen_int_test(test_num);
    } 
    else if (type == "strlexi") {
        gen_strlexi_test(test_num);
    } 
    else if (type == "strlenlexi") {
        gen_strlenlexi_test(test_num);
    } 
    else {
        cerr << "Loai bai kiem tra khong hop le!\n";
        return 1;
    }

    return 0;
}
