/*
 * Fahrzeug2.h
 *
 *  Created on: 2025年10月21日
 *      Author: Jiakun Yu
 *      vNeueStrecke写了一个头主义cpp一个字没写
 */

#ifndef FAHRZEUG_H_
#define FAHRZEUG_H_

#include "Simulationsobjekt.h"
#include <memory>
#include <string>
#include <iosfwd>
#include <limits>
#include <vector>

using namespace std;

class Weg;         // 前置声明
class Fahrzeug;    // 前置声明
class Kreuzung;
class Verhalten;

class Fahrzeug : public Simulationsobjekt
{
protected:
	double p_dMaxGeschwindigkeit; //载具最大速度
	double p_dGesamtStrecke; //行驶总里程
	double p_dGesamtZeit; // 总行驶时间
	double p_dZeit; //上一次模拟时间
	double p_dGeschwindigkeit;//目前行驶速度
	double TmpStrecke;//模拟段内行驶距离
	unique_ptr<Verhalten> p_pVerhalten;//汽车状态
	double p_dAbschnittStrecke;//汽车在路上已行驶的距离
	double p_dSchleusentor;//闸门距离
	int p_iPosition {-1};
	double dt {0.0};
public:
	Fahrzeug(); //构造函数(不带名字)
	Fahrzeug(const std::string p_sFahrzeugname); //带名字构造函数
	Fahrzeug(const std::string p_sFahrzeugname, const double p_dMaxGeschwindigkeit);//带最大速度构造函数
	Fahrzeug(const Fahrzeug&) = delete;// 禁用复制构造函数（防止两个对象拥有同样的ID）

    static void vKopf();//打印各项成员变量的表头
	void vAusgeben(std::ostream&) const override;//打印成员变量数据
	void vSimulieren() override; //通过每一轮模拟的时间差模拟当前载具运行状态
	virtual double dTanken(double dMenge = std::numeric_limits<double>::infinity());
	void vNeueStrecke(Weg& weg);
	void vNeueStrecke(Weg& weg, double startzeit);
	void vSetSchleusentor(double Laenge);
	void vAddAbschnittStrecke(double laenge);
	void vSetPosition(int position);

	double dGetMaxGeschwindigkeit() const;
	double dGetAbschnittStrecke() const;
	virtual double dGetGeschwindigkeit() const;
	double dGetSchleusentor() const;
	Fahrzeug& operator=(const Fahrzeug& rhs);// 自定义赋值运算符（只复制“创建时确定的数据”）
	bool operator<(const Fahrzeug& rhs) const; // 按总里程比较
	int iGetPosition() const;
    virtual bool bBlockiertVerkehr() const { return true; }

    virtual void vEinlesen(std::istream& is) override;
	virtual void vShow() {};

	virtual ~Fahrzeug(); //析构函数
};

std::istream& operator>>(std::istream& is, Fahrzeug& obj);

#endif /* FAHRZEUG_H_ */
