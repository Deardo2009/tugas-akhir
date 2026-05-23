#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>

using namespace std;

const string TABLES_FILE = "tables.csv";
const string BOOKINGS_FILE = "bookings.csv";
const string QUEUE_FILE = "antrian.csv";
const string MEMBERS_FILE = "members.csv"; 

// ==========================================
// 1 & 2. STRUCT, POINTER & LINKED LIST (MANUAL)
// ==========================================
struct Table {
    string id;
    string room_type;
    string status;
    Table* next; 
};
Table* table_head = nullptr;

void add_table_node(string id, string type, string status) {
    Table* new_table = new Table{id, type, status, nullptr};
    if (!table_head) {
        table_head = new_table;
    } else {
        Table* temp = table_head;
        while (temp->next) temp = temp->next;
        temp->next = new_table;
    }
}

// ==========================================
// 3. QUEUE MANUAL (Menggunakan Linked List)
// ==========================================
struct QueueNode {
    string name;
    QueueNode* next;
};

struct ManualQueue {
    QueueNode* front = nullptr;
    QueueNode* rear = nullptr;

    void push(string name) {
        QueueNode* temp = new QueueNode{name, nullptr};
        if (!rear) {
            front = rear = temp;
            return;
        }
        rear->next = temp;
        rear = temp;
    }

    void pop() {
        if (!front) return;
        QueueNode* temp = front;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
    }

    string get_front() {
        return front ? front->name : "";
    }

    bool empty() {
        return front == nullptr;
    }

    // Menghapus antrian di posisi mana saja berdasarkan nama
    bool remove_by_name(string target_name) {
        if (!front) return false;

        QueueNode* temp = front;
        QueueNode* prev = nullptr;

        while (temp) {
            if (temp->name == target_name) {
                if (temp == front) {
                    front = front->next;
                    if (!front) rear = nullptr;
                }
                else if (temp == rear) {
                    rear = prev;
                    rear->next = nullptr;
                }
                else {
                    prev->next = temp->next;
                }

                delete temp;
                return true;
            }
            prev = temp;
            temp = temp->next;
        }
        return false;
    }
};
ManualQueue vip_queue;
ManualQueue reg_queue;

// ==========================================
// 4. STACK MANUAL
// ==========================================
struct StackNode {
    string activity;
    StackNode* next;
};
StackNode* history_top = nullptr;

void push_history(string act) {
    StackNode* temp = new StackNode{act, history_top};
    history_top = temp;
}

// ==========================================
// 5. HASH TABLE MANUAL (Chaining Method)
// ==========================================
struct HashNode {
    string table_id;
    string user_name;
    HashNode* next;
};
const int HASH_SIZE = 10;
HashNode* hash_table[HASH_SIZE] = {nullptr};

int get_hash(string key) {
    int sum = 0;
    for (char c : key) sum += c;
    return sum % HASH_SIZE;
}

void insert_hash(string table_id, string user_name) {
    int index = get_hash(table_id);
    HashNode* new_node = new HashNode{table_id, user_name, hash_table[index]};
    hash_table[index] = new_node;
}

string search_hash(string table_id) {
    int index = get_hash(table_id);
    HashNode* temp = hash_table[index];
    while (temp) {
        if (temp->table_id == table_id) return temp->user_name;
        temp = temp->next;
    }
    return "-";
}

void delete_hash(string table_id) {
    int index = get_hash(table_id);
    HashNode* temp = hash_table[index];
    HashNode* prev = nullptr;
    while (temp) {
        if (temp->table_id == table_id) {
            if (prev) prev->next = temp->next;
            else hash_table[index] = temp->next;
            delete temp;
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}

// ==========================================
// 6. BINARY SEARCH TREE (BST) & REKURSIF
// ==========================================
struct TreeNode {
    string member_name;
    TreeNode* left;
    TreeNode* right;
}

;
TreeNode* member_root = nullptr;

TreeNode* insert_bst(TreeNode* root, string name) {
    if (!root) return new TreeNode{name, nullptr, nullptr};
    if (name < root->member_name) root->left = insert_bst(root->left, name);
    else if (name > root->member_name) root->right = insert_bst(root->right, name);
    return root;
}

bool search_bst(TreeNode* root, string name) {
    if (!root) return false;
    if (root->member_name == name) return true;
    if (name < root->member_name) return search_bst(root->left, name);
    return search_bst(root->right, name);
}

TreeNode* find_min_bst(TreeNode* root) {
    while (root && root->left != nullptr) {
        root = root->left;
    }
    return root;
}

TreeNode* delete_bst(TreeNode* root, string name, bool& found) {
    if (!root) return root;

    if (name < root->member_name) {
        root->left = delete_bst(root->left, name, found);
    } else if (name > root->member_name) {
        root->right = delete_bst(root->right, name, found);
    } 
    else {
        found = true;
        if (root->left == nullptr) {
            TreeNode* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            TreeNode* temp = root->left;
            delete root;
            return temp;
        }

        TreeNode* temp = find_min_bst(root->right);
        root->member_name = temp->member_name;
        root->right = delete_bst(root->right, temp->member_name, found);
    }
    return root;
}

void inorder_bst(TreeNode* root) {
    if (!root) return;
    inorder_bst(root->left);
    cout << " - " << root->member_name << "\n";
    inorder_bst(root->right);
}

void save_bst_to_file(TreeNode* root, ofstream& file) {
    if (!root) return;
    save_bst_to_file(root->left, file);
    file << root->member_name << "\n";
    save_bst_to_file(root->right, file);
}

// ==========================================
// 7. GRAPH (Adjacency Matrix)
// ==========================================
const int MAX_TABLES = 15;
int graph_matrix[MAX_TABLES][MAX_TABLES] = {0};

void init_graph() {
    graph_matrix[0][1] = 1; graph_matrix[1][0] = 1;
    graph_matrix[1][2] = 1; graph_matrix[2][1] = 1;
}

// ==========================================
// 8 & 9. SORTING & SEARCHING
// ==========================================
void sort_and_display_history() {
    if (!history_top) {
        cout << "[ Histori Kosong ]\n";
        return;
    }
    string arr[100];
    int count = 0;
    StackNode* temp = history_top;
    while (temp && count < 100) {
        arr[count++] = temp->activity;
        temp = temp->next;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }

    cout << "\n--- HISTORI AKTIVITAS (SORTED A-Z) ---\n";
    for (int i = 0; i < count; i++) {
        cout << " >> " << arr[i] << "\n";
    }
}

Table* search_table_linear(string id) {
    Table* temp = table_head;
    while (temp) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return nullptr;
}

// ==========================================
// FILE PERSISTENCE & LOGIC SYSTEM
// ==========================================
bool file_exists(const string& filename) {
    ifstream f(filename.c_str());
    return f.good();
}

void save_data() {
    ofstream f_tables(TABLES_FILE);
    f_tables << "id,room_type,status\n";
    Table* temp = table_head;
    while (temp) {
        f_tables << temp->id << "," << temp->room_type << "," << temp->status << "\n";
        temp = temp->next;
    }
    f_tables.close();

    ofstream f_bookings(BOOKINGS_FILE);
    f_bookings << "user_name,table_id\n";
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode* h_temp = hash_table[i];
        while (h_temp) {
            f_bookings << h_temp->user_name << "," << h_temp->table_id << "\n";
            h_temp = h_temp->next;
        }
    }
    f_bookings.close();

    ofstream f_members(MEMBERS_FILE);
    f_members << "member_name\n";
    save_bst_to_file(member_root, f_members);
    f_members.close();

    ofstream f_queue(QUEUE_FILE);
    f_queue << "name,queue_type\n";
    
    QueueNode* q_vip = vip_queue.front;
    while (q_vip) {
        f_queue << q_vip->name << ",VIP\n";
        q_vip = q_vip->next;
    }
    
    QueueNode* q_reg = reg_queue.front;
    while (q_reg) {
        f_queue << q_reg->name << ",Regular\n";
        q_reg = q_reg->next;
    }
    f_queue.close();
}

void load_data() {
    for (int i = 1; i <= 5; ++i) add_table_node("V" + to_string(i), "VIP", "kosong");
    for (int i = 1; i <= 10; ++i) add_table_node("R" + to_string(i), "Regular", "kosong");

    if (file_exists(BOOKINGS_FILE)) {
        ifstream f_bookings(BOOKINGS_FILE);
        string line, user, t_id;
        getline(f_bookings, line); 
        while (getline(f_bookings, line)) {
            stringstream ss(line);
            getline(ss, user, ',');
            getline(ss, t_id, '\n');
            if (!t_id.empty() && t_id.back() == '\r') t_id.pop_back();
            
            if(!user.empty() && !t_id.empty()){
                insert_hash(t_id, user);
                Table* t = search_table_linear(t_id);
                if (t) t->status = "dipakai";
            }
        }
        f_bookings.close();
    }

    if (file_exists(MEMBERS_FILE)) {
        ifstream f_members(MEMBERS_FILE);
        string line;
        getline(f_members, line); 
        while (getline(f_members, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (!line.empty()) {
                member_root = insert_bst(member_root, line);
            }
        }
        f_members.close();
    } else {
        member_root = insert_bst(member_root, "Dearr");
    }

    if (file_exists(QUEUE_FILE)) {
        ifstream f_queue(QUEUE_FILE);
        string line, q_name, q_type;
        getline(f_queue, line); 
        while (getline(f_queue, line)) {
            stringstream ss(line);
            getline(ss, q_name, ',');
            getline(ss, q_type, '\n');
            if (!q_type.empty() && q_type.back() == '\r') q_type.pop_back();
            
            if (!q_name.empty()) {
                if (q_type == "VIP") {
                    vip_queue.push(q_name);
                } else if (q_type == "Regular") {
                    reg_queue.push(q_name);
                }
            }
        }
        f_queue.close();
    }
}

void check_and_assign_queue(string room_type) {
    bool is_vip = (room_type == "VIP");
    if (is_vip && vip_queue.empty()) return;
    if (!is_vip && reg_queue.empty()) return;

    Table* temp = table_head;
    while (temp) {
        if (temp->room_type == room_type && temp->status == "kosong") {
            string next_user = is_vip ? vip_queue.get_front() : reg_queue.get_front();
            if (is_vip) vip_queue.pop(); else reg_queue.pop();

            temp->status = "dipakai";
            insert_hash(temp->id, next_user);

            push_history("Meja " + temp->id + " diisi oleh antrian: " + next_user);
            cout << "\nAntrian diproses! Meja " << temp->id << " dipakai oleh " << next_user << ".\n";
            break;
        }
        temp = temp->next;
    }
}

// ==========================================
// INTERFACE MENU & DISPLAY FUNCTIONS
// ==========================================
void display_queues() {
    cout << "\n================ DAFTAR ANTRIAN BILLIARD ================\n";
    cout << "[ ANTRIAN VIP ]\n";
    if (vip_queue.empty()) cout << "  (Kosong)\n";
    else {
        QueueNode* temp = vip_queue.front;
        int posisi = 1;
        while (temp) {
            cout << "  " << posisi << ". " << temp->name << "\n";
            posisi++;
            temp = temp->next;
        }
    }

    cout << "\n[ ANTRIAN REGULAR ]\n";
    if (reg_queue.empty()) cout << "  (Kosong)\n";
    else {
        QueueNode* temp = reg_queue.front;
        int posisi = 1;
        while (temp) {
            cout << "  " << posisi << ". " << temp->name << "\n";
            posisi++;
            temp = temp->next;
        }
    }
    cout << "=========================================================\n";
}

// UPDATE: Modifikasi Fungsi Cancel (Bisa antrian & bisa booking)
void cancel_menu() {
    cout << "\n--- MENU PEMBATALAN (CANCEL) ---\n";
    cout << "1. Batalkan Antrian\n";
    cout << "2. Batalkan Booking Meja\n";
    cout << "Pilih jenis pembatalan (1-2): ";
    string tipe_cancel;
    cin >> tipe_cancel;

    if (tipe_cancel == "1") {
        cout << "\nMasukkan Nama Anda yang terdaftar di antrian: ";
        string nama;
        cin.ignore();
        getline(cin, nama);

        cout << "Pilih Tipe Antrian (1. VIP / 2. Regular): ";
        string pilihan;
        cin >> pilihan;

        bool berhasil = false;
        if (pilihan == "1") berhasil = vip_queue.remove_by_name(nama);
        else if (pilihan == "2") berhasil = reg_queue.remove_by_name(nama);
        else {
            cout << "Pilihan tidak valid!\n";
            return;
        }

        if (berhasil) {
            push_history("Cancel Antrian: " + nama);
            cout << "Sukses! Antrian atas nama \"" << nama << "\" telah dibatalkan.\n";
            save_data();
        } else {
            cout << "Gagal! Nama tidak ditemukan di antrian.\n";
        }
    } 
    else if (tipe_cancel == "2") {
        cout << "\nMasukkan ID Meja yang ingin dicancel (contoh: V1 / R1): ";
        string t_id;
        cin >> t_id;
        transform(t_id.begin(), t_id.end(), t_id.begin(), ::toupper);

        Table* target_table = search_table_linear(t_id);

        if (!target_table || target_table->status == "kosong") {
            cout << "Meja tidak valid atau sedang kosong (tidak ada booking)!\n";
            return;
        }

        string nama_pemesan = search_hash(t_id);
        
        // Eksekusi hapus dari Hash Table & kosongkan meja
        delete_hash(t_id);
        target_table->status = "kosong";

        push_history("Cancel Booking: " + nama_pemesan + " batal memakai Meja " + t_id);
        cout << "Sukses! Booking Meja " << t_id << " atas nama \"" << nama_pemesan << "\" telah dibatalkan.\n";

        // Fitur Cerdas: Setelah dibatalkan, langsung cek apakah ada antrian yang bisa masuk menggantikan
        check_and_assign_queue(target_table->room_type);
        save_data();
    } 
    else {
        cout << "Pilihan tidak valid!\n";
    }
}

void booking_table() {
    cout << "\n--- BOOKING MEJA ---\n";
    cout << "Masukkan Nama Anda: ";
    string nama;
    cin.ignore();
    getline(cin, nama);

    if (search_bst(member_root, nama)) {
        cout << "Anda terdeteksi sebagai Member VIP Billiard!\n";
    }

    cout << "Pilih Tipe Ruangan (1. VIP / 2. Regular): ";
    string pilihan;
    cin >> pilihan;
    string room_type = (pilihan == "1") ? "VIP" : "Regular";

    Table* temp = table_head;
    Table* meja_ditemukan = nullptr;
    while (temp) {
        if (temp->room_type == room_type && temp->status == "kosong") {
            meja_ditemukan = temp;
            break;
        }
        temp = temp->next;
    }

    if (meja_ditemukan) {
        meja_ditemukan->status = "dipakai";
        insert_hash(meja_ditemukan->id, nama);
        push_history("Booking: " + nama + " memakai Meja " + meja_ditemukan->id);
        cout << "Sukses! Anda mendapatkan Meja " << meja_ditemukan->id << ".\n";
    } else {
        if (room_type == "VIP") vip_queue.push(nama);
        else reg_queue.push(nama);
        push_history("Masuk Antrian: " + nama);
        cout << "Meja penuh! Nama dimasukkan ke antrian.\n";
    }
    save_data(); 
}

void finish_table() {
    cout << "\n--- MEJA SELESAI DIGUNAKAN ---\n";
    cout << "Masukkan ID Meja (contoh: V1 / R1): ";
    string t_id;
    cin >> t_id;
    transform(t_id.begin(), t_id.end(), t_id.begin(), ::toupper);

    Table* target_table = search_table_linear(t_id);

    if (!target_table || target_table->status == "kosong") {
        cout << "Meja tidak valid atau sedang kosong!\n";
        return;
    }

    string user_sebelumnya = search_hash(t_id);
    delete_hash(t_id);
    target_table->status = "kosong";

    push_history("Selesai Bermain: " + user_sebelumnya + " mengosongkan Meja " + t_id);
    cout << "Meja " << t_id << " telah selesai digunakan oleh " << user_sebelumnya << ".\n";

    check_and_assign_queue(target_table->room_type);
    save_data();
}

void display_tables() {
    cout << "\n================ STATUS MEJA BILLIARD ================\n";
    Table* temp = table_head;
    while (temp) {
        string pengguna = search_hash(temp->id);
        cout << temp->id << " | " << temp->room_type << " | " << temp->status << " | Pengguna: " << pengguna << "\n";
        temp = temp->next;
    }
}

void menu_add_member() {
    cout << "\n--- TAMBAH MEMBER BARU ---\n";
    cout << "Masukkan Nama Member Baru: ";
    string nama;
    cin.ignore();
    getline(cin, nama);
    
    if (nama.empty()) {
        cout << "Nama tidak boleh kosong!\n";
        return;
    }
    
    if (search_bst(member_root, nama)) {
        cout << "Nama \"" << nama << "\" sudah terdaftar sebagai member.\n";
    } else {
        member_root = insert_bst(member_root, nama);
        push_history("Registrasi Member: " + nama);
        cout << "Sukses! \"" << nama << "\" berhasil didaftarkan sebagai member VIP.\n";
        save_data(); 
    }
}

void menu_delete_member() {
    cout << "\n--- HAPUS DATA MEMBER ---\n";
    cout << "Masukkan Nama Member yang ingin dihapus: ";
    string nama;
    cin.ignore();
    getline(cin, nama);
    
    bool found = false;
    member_root = delete_bst(member_root, nama, found);
    
    if (found) {
        push_history("Hapus Member: " + nama);
        cout << "Sukses! Member bernama \"" << nama << "\" telah dihapus dari sistem.\n";
        save_data(); 
    } else {
        cout << "Gagal! Member bernama \"" << nama << "\" tidak ditemukan.\n";
    }
}

// ==========================================
// MAIN FUNCTION
// ==========================================
int main() {
    load_data(); 
    init_graph();

    while (true) {
        cout << "\n=== MANUAL BILLIARD SYSTEM ===\n";
        cout << "1. Lihat Status Meja\n";
        cout << "2. Booking Meja\n";
        cout << "3. Tutup Meja\n";
        cout << "4. Lihat Daftar Antrian\n";
        cout << "5. Pembatalan (Cancel Antrian / Booking)\n"; // <-- Judul Menu Diperjelas
        cout << "6. Lihat Histori\n";
        cout << "7. Kelola Member\n";
        cout << "8. Simpan & Keluar\n";
        cout << "Pilih menu (1-8): ";
        
        string pilihan;
        cin >> pilihan;

        if (pilihan == "1") display_tables();
        else if (pilihan == "2") booking_table();
        else if (pilihan == "3") finish_table();
        else if (pilihan == "4") display_queues();
        else if (pilihan == "5") cancel_menu();         // <-- Memanggil menu cancel baru
        else if (pilihan == "6") sort_and_display_history();
        else if (pilihan == "7") {
            while (true) {
                cout << "\n=== SUB-MENU KELOLA MEMBER ===\n";
                cout << "1. Tampilkan Semua Member\n";
                cout << "2. Tambah Member Baru\n";
                cout << "3. Hapus Member\n";
                cout << "4. Kembali ke Menu Utama\n";
                cout << "Pilih sub-menu (1-4): ";
                string sub_pilih;
                cin >> sub_pilih;
                
                if (sub_pilih == "1") {
                    cout << "\n--- DAFTAR MEMBER TERDAFTAR (BST) ---\n";
                    if (!member_root) cout << "[ Belum ada member terdaftar ]\n";
                    else inorder_bst(member_root);
                } 
                else if (sub_pilih == "2") menu_add_member();
                else if (sub_pilih == "3") menu_delete_member();
                else if (sub_pilih == "4") break;
                else cout << "Pilihan tidak valid!\n";
            }
        }
        else if (pilihan == "8") {
            save_data();
            break;
        }
        else {
            cout << "Pilihan tidak valid! Masukkan angka 1-8.\n";
        }
    }
    return 0;
}