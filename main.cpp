#include <pybind11/embed.h>
#include <iostream>
#include <string>
#include <algorithm>
#include <thread>
#include <csignal>
#include <atomic>
#include <chrono>

#include "database/db.h"
#include "src/aplay.cpp"

std::atomic<bool> running{true};

void signal_handler(int signum){
    std::cout << "\n[Info] 終了シグナルを受信 (signal: " << signum << ")" << std::endl;
    running = false;
}

void entry_student(){       
    int num = std::rand() % 5;
    std::string path = "database/wav/";
    path += entrySoundPath[num];
    path += ".wav";
    zundamon_wav(path);  
}                           
                            
void exit_student(){        
    int num = std::rand() % 5;
    std::string path = "database/wav/";
    path += exitSoundPath[num];
    path += ".wav";
    zundamon_wav(path);  
}  

void nfc_py_read(){     
    pybind11::scoped_interpreter guard{};
    std::cout << "[C++ Main] pybind11 認証システムを開始します" << std::endl;
    try {
        pybind11::module_ sys = pybind11::module::import("sys");
        sys.attr("path").cast<pybind11::list>().append("./src/");
        sys.attr("path").cast<pybind11::list>().append(".");

        pybind11::module_ nfc_mod = pybind11::module_::import("nfc_reader");

        std::cout << "カードをかざして下さい" << std::endl;
        while(running){
            std::string student_id = nfc_mod.attr("NFCReader")().attr("read_student_id")().cast<std::string>();

            if(!running) break;
            if(student_id.empty() || student_id.rfind("Error", 0) == 0){
                continue;
            }

            if(!student_id.empty() && student_id.rfind("Error", 0) != 0){
                std::cout << "[Success] 学籍番号: " << student_id << std::endl;
                if(lab_member_id.count(student_id)){
                    std::string v = lab_member_id.at(student_id);
                    if(count_member_id.at(student_id) == 0){
                        entry_student();
                        count_member_id.at(student_id) = 1;
                        std::cout << v << "さん，こんにちは" << std::endl;
                    }else if(count_member_id.at(student_id) == 1){
                        exit_student();
                        count_member_id.at(student_id) = 0;
                        std::cout << v << "さん，さようなら" << std::endl;
                    }
                }else{
                    std::cout << "未登録のメンバーです" << std::endl;
                }
            }else{
                std::cerr << "[Error] 読み取り失敗; " << student_id << std::endl;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(2000));
        }
    }
    catch (pybind11::error_already_set &e){
        if(e.matches(PyExc_KeyboardInterrupt)){
            std::cout << "[Info] KeyboardInterruptを受信しました" << std::endl;
        }else if(running){
            std::cerr << "[Except] Python側での例外発生:\n" << e.what() << std::endl;
        }
    }
    std::cout << "[Info] NFCリーダーを停止しました" << std::endl;
}

int main(){
    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);

    std::thread reader(nfc_py_read);
    reader.join();

    std::cout << "[Info] システムを終了します" << std::endl;
    return 0;
}
