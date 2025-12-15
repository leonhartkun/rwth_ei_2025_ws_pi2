#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>
#include <iomanip>
#include <cmath>
#include "Fahrzeug.h"
#include "PKW.h"
#include "Fahrrad.h"

using namespace std;

// === 全局时钟 & 浮点容差（AB1 要求） ===
double dGlobaleZeit = 0.0;          // 全局时间，小时 :contentReference[oaicite:1]{index=1}
double dEpsilon     = 1e-6;         // 浮点比较容差（等于/触发点用 fabs(diff) <= eps）

// 小工具：统一时间步进打印
static void print_step_banner(int step_idx, double zeit)
{
    cout << "\n---- step " << step_idx << " | globale_zeit = "
         << fixed << setprecision(2) << zeit << " h ----\n\n";
}

// =============== v_aufgabe_1 ==================
// 目标：静态/动态对象、析构验证；unique_ptr / shared_ptr 基础；
//       所有权 move 进 vector，clear 触发析构；use_count 演示。
// 依据：AB1 §4.2（构造/析构/智能指针/容器） :contentReference[oaicite:2]{index=2}
void v_aufgabe_1()
{
    cout << "\n================ v_aufgabe_1 ================\n";

    // 1) 静态 & 动态
    {
        Fahrzeug f_static("static_fzg"); // 作用域结束触发析构
        Fahrzeug* f_dyn = new Fahrzeug("dyn_fzg");
        delete f_dyn;                    // 立即手动释放，验证析构顺序
    }

    // 2) unique_ptr / shared_ptr 基础
    auto u1 = make_unique<Fahrzeug>("u1");
    auto u2 = make_unique<Fahrzeug>("u2");

    auto s1 = make_shared<Fahrzeug>("s1");
    auto s2 = make_shared<Fahrzeug>("s2");

    cout << "shared_ptr use_count before alias: " << s1.use_count() << "\n";
    auto s1_alias = s1; // 额外一份共享所有权
    cout << "shared_ptr use_count after  alias: " << s1.use_count() << "\n";

    // 3) vector<unique_ptr<Fahrzeug>>：只能移动不能拷贝
    vector<unique_ptr<Fahrzeug>> vec_u;
    vec_u.push_back(std::move(u1));
    vec_u.push_back(std::move(u2));
    // clear 触发其中对象析构
    vec_u.clear();

    // 4) vector<shared_ptr<Fahrzeug>>
    vector<shared_ptr<Fahrzeug>> vec_s;
    vec_s.push_back(s1);          // 拷贝（+1）
    vec_s.push_back(std::move(s2)); // 移动（引用计数不变）
    cout << "s1.use_count (in vec): " << s1.use_count() << "\n";
    cout << "s1_alias.use_count  : " << s1_alias.use_count() << "\n";

    // 作用域结束：验证 shared_ptr 生命周期
}

// =============== v_aufgabe_1a ==================
// 目标：从控制台读入 3 辆车（名字 + vmax），放入 vector<unique_ptr<Fahrzeug>>，
//       多步模拟并输出。此函数按 AB1 §4.2(9) 实现，但默认不在 main 调用以免阻塞。 :contentReference[oaicite:3]{index=3}
void v_aufgabe_1a()
{
    cout << "\n================ v_aufgabe_1a ================\n";
    cout << "(console) 请输入 3 辆车：<name> <vmax>，例如：A1 40\n";

    vector<unique_ptr<Fahrzeug>> fzgs;
    for (int i = 0; i < 3; ++i)
    {
        string name; double vmax;
        if (!(cin >> name >> vmax)) { cerr << "输入结束/格式不对，提前退出。\n"; return; }
        fzgs.push_back(make_unique<Fahrzeug>(name, vmax));
    }

    const double d_takt = 0.5;
    for (int step = 0; step <= 8; ++step)
    {
        print_step_banner(step, dGlobaleZeit);
        Fahrzeug::vKopf(); cout << "\n";
        for (auto& f : fzgs)
        {
            f->vSimulieren();
            cout << *f << "\n";
        }
        dGlobaleZeit += d_takt;
    }
}

// =============== v_aufgabe_2 ==================
// 目标：派生类 PKW / Fahrrad 放入 vector<unique_ptr<Fahrzeug>>，统一多态模拟；
//       t=3h 加油（在测试程序里判断，不在 dTanken 内部判断）；每步输出；
//       双精度比较用 ε / fabs 按要求处理。
// 依据：AB1 §4.3(4)（容器+多态）与“3 小时加油”说明、浮点比较提示。 :contentReference[oaicite:4]{index=4}
void v_aufgabe_2()
{
    cout << "\n================ v_aufgabe_2 ================\n";

    vector<unique_ptr<Fahrzeug>> fzgs;
    fzgs.push_back(make_unique<PKW>("Audi",  180.0,  6));   // L/100km
    fzgs.push_back(make_unique<PKW>("BMW",   220.0, 12, 64));
    fzgs.push_back(make_unique<Fahrrad>("BMX", 25.0));
    fzgs.push_back(make_unique<Fahrrad>("Canyon", 42.0));

    const double d_takt = 0.25;
    const double t_tanken = 3.0;

    // 模拟 0 → 6 h
    for (int step = 0; dGlobaleZeit <= 6.0 + dEpsilon; ++step)
    {
        print_step_banner(step, dGlobaleZeit);
        Fahrzeug::vKopf(); cout << "\n";

        // 在 t=3h（允许±半个步长容差）统一“加油”
        const bool is_tanken_now = (std::fabs(dGlobaleZeit - t_tanken) <= d_takt/2.0 + dEpsilon);

        for (auto& f : fzgs)
        {
            f->vSimulieren();

            if (is_tanken_now)
            {
                // 基类虚函数；对 PKW 生效，对 Fahrrad/无油箱类按要求“什么都不做”
                f->dTanken(); // 默认参数 = “加满” 由派生类实现（若支持）
            }

            cout << *f << "\n";
        }

        dGlobaleZeit += d_takt;
    }
}

// =============== v_aufgabe_3 ==================
// 目标：<< 输出、operator<（按总里程）、= 赋值运算符的测试；
//       排序演示（shared_ptr 容器中解引用比较 *a < *b）。
// 依据：AB1 §4.4（vAusgeben(ostream&)、operator<<、operator<、=） :contentReference[oaicite:5]{index=5}
void v_aufgabe_3()
{
    cout << "\n================ v_aufgabe_3 ================\n";

    // 三辆车：先各自模拟一段，制造不同的总里程
    auto a = make_shared<PKW>("FA", 60.0, 0.02);
    auto b = make_shared<PKW>("FB", 80.0, 0.05);
    auto c = make_shared<PKW>("FC", 40.0, 0.01);

    // 先来两步 0.5h
    double old_time = dGlobaleZeit;
    double d_takt = 0.5;
    for (int i = 0; i < 2; ++i)
    {
        print_step_banner(i, dGlobaleZeit);
        Fahrzeug::vKopf(); cout << "\n";
        a->vSimulieren(); b->vSimulieren(); c->vSimulieren();
        cout << *a << "\n" << *b << "\n" << *c << "\n";
        dGlobaleZeit += d_takt;
    }

    // 排序（按总里程升序）：需要 *lhs < *rhs
    vector<shared_ptr<Fahrzeug>> v{a, b, c};
    sort(v.begin(), v.end(),
         [](const shared_ptr<Fahrzeug>& lhs, const shared_ptr<Fahrzeug>& rhs)
         { return *lhs < *rhs; });
    cout << "\n-- sort by gesamtstrecke (operator<) --\n";
    Fahrzeug::vKopf(); cout << "\n";
    for (auto& f : v) cout << *f << "\n";

    // 赋值运算符测试：仅拷贝“创建时确定的元数据”（按你的实现为名字）
    cout << "\n-- operator= test --\n";
    cout << "before: " << *a << "\n";
    cout << "assign  b -> a\n";
    *a = *b;       // 注意：ID 不应被复制；这里只测试你当前实现的可复制内容
    cout << "after : " << *a << "\n";

    // 恢复全局时间（不污染后续）
    dGlobaleZeit = old_time;
}



void vAufgabe_AB1() {

    int l = 0; // Laufindex für gezielte AUsgabe
    vector<int> ausgabe{15};
    double dTakt = 0.3;

    std::vector<unique_ptr<Fahrzeug>> vecFahrzeuge;
    vecFahrzeuge.push_back(make_unique <PKW>("Audi", 217, 10.7));
    vecFahrzeuge.push_back(make_unique <Fahrrad>("BMX", 21.4));
    for (dGlobaleZeit = 0; dGlobaleZeit < 6; dGlobaleZeit += dTakt)
    {
        auto itL = find(ausgabe.begin(), ausgabe.end(), l);
        if (itL != ausgabe.end()) {
            std::cout << std::endl << l <<  " Globalezeit = " << dGlobaleZeit << std::endl;
            Fahrzeug::vKopf();
            cout<<endl;
        }

        for (int i = 0; i < vecFahrzeuge.size(); i++)
        {
            vecFahrzeuge[i]->vSimulieren();
            if (fabs(dGlobaleZeit - 3.0) < dTakt/2)
            {
                vecFahrzeuge[i]->dTanken();
            }
            if (itL != ausgabe.end()) {
                std::cout << *vecFahrzeuge[i] << endl;
            }
        }
        l++;
    }
    char c;
    std::cin >> c;
}

int main()
{
    // 按 AB1 的章节顺序组织调用（都为“非交互测试”版本）
    //v_aufgabe_1();
    //v_aufgabe_2();
    //v_aufgabe_3();

    // 若要测试“控制台读 3 辆车”的交互版本，请解开下一行：
    v_aufgabe_1a();
	// vAufgabe_AB1();
    cout << "\n===== done. =====\n";
    return 0;
}
