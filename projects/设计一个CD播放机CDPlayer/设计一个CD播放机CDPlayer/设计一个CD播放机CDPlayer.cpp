// 设计一个CD播放机CDPlayer.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include <string>
using namespace std;

class CD {
public:
    CD(string name, string songs[]);
    string getSinger();
    string getSong(int index);
    void listSongs();
private:
    string singer;
    string songs[6];
};
CD::CD(string name, string insongs[]) {
    singer = name;
    for (int i = 0; i < 6; i++) {
        songs[i] = insongs[i];
    }
}
string CD::getSinger() {
    return singer;
}
string CD::getSong(int index) {
    if (index >= 0 && index <= 5) {
        return songs[index];
    }
    else {
        return "Wrong index";
    }
}
void CD::listSongs() {
    cout << "Singer: " << singer << endl;
    for (int i = 0; i < 6; i++) {
        cout << i + 1 << "." << songs[i] << endl;
    }
}

class CDPlayer {
public:
    CDPlayer();
    void showMenu();
    void insertCD(CD* cd);
    CD* ejectCD();
    void play();
private:
    CD* cd;
    bool cdIn;
};
CDPlayer::CDPlayer() {
    cd = nullptr;
    cdIn = false;
}
void CDPlayer::showMenu() {
    cout << "*********************************" << endl;
    cout << "*  1. 播放 CD                    *" << endl;
    cout << "*  2. 插入 CD                    *" << endl;
    cout << "*  3. 弹出 CD                    *" << endl;
    cout << "*  0. 关机                       *" << endl;
    cout << "*********************************" << endl;
}
void CDPlayer::insertCD(CD* inputcd) {
    if (cdIn == true) {
        cout << "里面已经有了一张CD，请先取出！" << endl;
    }
    else {
        cd = inputcd;
        cdIn = true;
        cout << "插入了 " << cd->getSinger() << " 的CD......" << endl;
    }
}
CD* CDPlayer::ejectCD() {
    if (cdIn == false) {
        cout << "CDPlayer里没有CD，无法弹出！" << endl;
        return nullptr;
    }
    else {
        cout << "弹出了 " << cd->getSinger() << " 的CD......" << endl;
        CD* temp = cd;
        cdIn = false;
        cd = nullptr;
        return temp;
    }
}
void CDPlayer::play() {
    if (cdIn == false) {
        cout << "CDPlayer里没有CD，无法播放！" << endl;
    }
    else {
        cout << "正在播放 " << cd->getSinger() << " 的CD......" << endl;
        cd->listSongs();
    }
}
void main() {
    string name;
    string songs[6];
    cout << "制造CD......" << endl;
    // 输入歌手名字 
    cout << "  Singer's Name: ";
    cin >> name;  // 输入：周杰伦 
    // 输入该歌手的六首歌名（青花瓷、菊花台、双节棍等） 
    for (int i = 0; i < 6; i++) {
        cout << "  song" << (i + 1) << "#: ";
        cin >> songs[i];
    }
    CD cd(name, songs);   //制造CD 
    cd.listSongs();
    //显示CD的内容 
    CDPlayer player;
    player.showMenu();
    /* 播放 */
    player.play();
    /* 插入CD */
    //制造CDplayer 
    //生成播放机的按钮 
    //打印：Please insert CD first 
    player.insertCD(&cd); //打印：插入了周杰伦的CD...... 
    /* 播放 */
    player.play();
    //打印：正在播放周杰伦的CD......
    player.ejectCD();
    //打印：弹出了周杰伦的CD...... 
    /* 另造一张CD，歌手和歌的录入省略。*/
    string name2;
    string songs2[6];
    CD cd2(name2, songs2);
    player.insertCD(&cd2);
    player.play();
}

// 运行程序: Ctrl + F5 或调试 >“开始执行(不调试)”菜单
// 调试程序: F5 或调试 >“开始调试”菜单

// 入门使用技巧: 
//   1. 使用解决方案资源管理器窗口添加/管理文件
//   2. 使用团队资源管理器窗口连接到源代码管理
//   3. 使用输出窗口查看生成输出和其他消息
//   4. 使用错误列表窗口查看错误
//   5. 转到“项目”>“添加新项”以创建新的代码文件，或转到“项目”>“添加现有项”以将现有代码文件添加到项目
//   6. 将来，若要再次打开此项目，请转到“文件”>“打开”>“项目”并选择 .sln 文件
