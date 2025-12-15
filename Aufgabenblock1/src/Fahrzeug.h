/*
 * Fahrzeug1.h
 *
 *  Created on: 2025年10月21日
 *      Author: Jiakun Yu
 */

#ifndef FAHRZEUG_H_
#define FAHRZEUG_H_


#include <iostream>
#include <limits>

extern double dGlobaleZeit;  // 获取全局时钟变量

class Fahrzeug {

private:
	int static p_iMaxID; //递增id必要变量，不必改

protected:
	const int p_iID; //载具id，不必改
	std::string p_sName; //载具名字
	const double p_dMaxGeschwindigkeit; //载具最大速度
	double p_dGesamtStrecke; //行驶总里程
	double p_dGesamtZeit; // 总行驶时间
	double p_dZeit; //上一次模拟时间
	double p_dGeschwindigkeit;//目前行驶速度
	double TmpStrecke;
public:
	Fahrzeug(); //构造函数(不带名字)
	Fahrzeug(const std::string p_sFahrzeugname); //带名字构造函数
	Fahrzeug(const std::string p_sFahrzeugname, const double p_dMaxGeschwindigkeit);//带最大速度构造函数
	Fahrzeug(const Fahrzeug&) = delete;// 禁用复制构造函数（防止两个对象拥有同样的ID）

	static void vKopf();//打印各项成员变量的表头
	virtual void vAusgeben(std::ostream&) const;//打印成员变量数据

	virtual void vSimulieren(); //通过每一轮模拟的时间差模拟当前载具运行状态

	Fahrzeug& operator=(const Fahrzeug& rhs);// 自定义赋值运算符（只复制“创建时确定的数据”）
	bool operator<(const Fahrzeug& rhs) const; // 按总里程比较

	virtual double dTanken(double dMenge = std::numeric_limits<double>::infinity());

	virtual ~Fahrzeug(); //析构函数
};

std::ostream& operator<<(std::ostream& o, const Fahrzeug& f);//构造运算符

#endif /* FAHRZEUG_H_ */
