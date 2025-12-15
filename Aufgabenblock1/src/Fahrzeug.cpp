/*
 * Fahrzeug1.cpp
 *
 *  Created on: 2025年10月21日
 *      Author: Jiakun Yu
 */

#include "Fahrzeug.h"
#include <iomanip>

using namespace std;
int Fahrzeug::p_iMaxID = 0;

Fahrzeug::Fahrzeug()
				: p_sName(""),
				  p_iID(++p_iMaxID),
				  p_dMaxGeschwindigkeit(0.0),
				  p_dGesamtStrecke(0.0),
			  	  p_dGesamtZeit(0.0),
				  p_dZeit(0.0),
				  TmpStrecke(0.0),
				  p_dGeschwindigkeit(0.0)
{
	/* 构造无源生成函数，用于记录车辆名字(无源使用"")
	 * 以及使用p_iMaxID递增记录车辆id(p_iID)
	 * 未传入的数据全部置零
	 * 并进行信息的输出
	 */
	cout<<"create Fahrzeug: " << p_sName << ", ID = " << p_iID << endl;
}

Fahrzeug::Fahrzeug(const string p_sFahrzeugname)
				: p_sName(p_sFahrzeugname),
				  p_iID(++p_iMaxID),
				  p_dMaxGeschwindigkeit(0.0),
				  p_dGesamtStrecke(0.0),
			  	  p_dGesamtZeit(0.0),
				  p_dZeit(0.0),
				  TmpStrecke(0.0),
				  p_dGeschwindigkeit(0.0)
{
	/* 构造有源生成函数，用于记录车辆名字(p_sFahrzeugname)
	 * 以及使用p_iMaxID递增记录车辆id(p_iID)
	 * 未传入的数据全部置零
	 * 并进行信息的输出
	 */
	cout<<"create Fahrzeug: " << p_sName << ", ID = " << p_iID << endl;
}

Fahrzeug::Fahrzeug(const string p_sFahrzeugname, const double MaxGeschwindigkeit)
				: p_sName(p_sFahrzeugname),
				  p_iID(++p_iMaxID),
				  p_dMaxGeschwindigkeit(MaxGeschwindigkeit > 0 ? MaxGeschwindigkeit : 0.0), // 重点
				  p_dGesamtStrecke(0.0),
				  p_dGesamtZeit(0.0),
				  p_dZeit(0.0),
				  TmpStrecke(0.0),
				  p_dGeschwindigkeit(MaxGeschwindigkeit)
{
	/* 构造有源生成函数，用于记录车辆名字(p_sFahrzeugname),车辆最大速度(p_dMaxGeschwindigkeit)
	* 以及使用p_iMaxID递增记录车辆id(p_iID)
	* 未传入的数据全部置零
    * 并进行信息的输出
    */
    if (MaxGeschwindigkeit <= 0) {
        std::cerr << "Warning! max_speed not available, the speed must bigger than 0! ("
                  << p_dMaxGeschwindigkeit << "). Setze auf 0." << std::endl;
    }
    cout<<"create Fahrzeug: " << p_sName << ", ID = " << p_iID << ", vmax= " << p_dMaxGeschwindigkeit << "\n"
		<< "other member: gesamtstrecke: " << p_dGesamtStrecke << ", GesamtZeit: "<< p_dGesamtZeit << ", Zeit: " << p_dZeit <<endl;
}

void Fahrzeug::vKopf()
{
	/*
	 * 格式化输出表头
	 */
	    cout << left << "|"
	    		 << setw(5)  << "ID" << "|"
	         << setw(10) << "Name" << "|"
	         << setw(20) << "MaxGeschw." << "|"
	         << setw(15) << "Gesamtstrecke" << "|"
	         << setw(20) << "Gesamtverbrauch" << "|"
	         << setw(15) << "Tankinhalt" << "|"
	         << setw(15) << "AktuellGeschw." << "|"  // 最后一列
	         << endl
	         << string(120, '-')
			 << endl;

}

void Fahrzeug::vAusgeben(std::ostream& o) const
{
    o  << "|"
       << right << setw(5)  << p_iID << "|"
       << left  << setw(10) << p_sName << "|"
       << left  << setw(20) << fixed << setprecision(2) << p_dMaxGeschwindigkeit << "|"
       << left  << setw(15) << fixed << setprecision(2) << p_dGesamtStrecke << "|";
}

void Fahrzeug::vSimulieren()
{
    //通过计算时间差模拟各项数据
	if (p_dGeschwindigkeit <= 0.0)
	{
		p_dGeschwindigkeit = p_dMaxGeschwindigkeit;
	}
    double dt = dGlobaleZeit - p_dZeit;// 计算与上次处理的时间差
    if (dt <= 0.0) return;// 防重复处理 / 非法回退保护：同一时刻或倒退都不更新
    TmpStrecke = p_dGeschwindigkeit * dt;
    p_dGesamtStrecke += TmpStrecke;// 以给定速度行驶
    p_dGesamtZeit += dt;// 累计总行驶时间
    p_dZeit = dGlobaleZeit;// 更新“最后一次处理时间”为当前全局时刻

}

Fahrzeug& Fahrzeug::operator=(const Fahrzeug& rhs)
{
    if (this == &rhs)
        return *this;

    // 拷贝基本数据
    this->p_sName = rhs.p_sName;
    return *this;
}

bool Fahrzeug::operator<(const Fahrzeug& rhs) const
{
    return this->p_dGesamtStrecke < rhs.p_dGesamtStrecke;
}

double Fahrzeug::dTanken(double) {
    // 基类默认“不加油”，返回 0。让 Fahrrad 之类不需要实现也能实例化。
}


Fahrzeug::~Fahrzeug() {
	/* 构造析构函数
	 * 输出删除/析构信息
	 */
	cout<<"delete Fahrzeug: " << p_sName << ", ID = " << p_iID <<endl;

}

std::ostream& operator<<(std::ostream& o, const Fahrzeug& f)
{
    f.vAusgeben(o);
    return o;
}
