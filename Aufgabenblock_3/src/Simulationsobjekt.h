/*
 * Simulationsobjekt.h
 *
 *  Created on: 2025年11月6日
 *      Author: leonh
 *
 *      目前任务：更改vkopf和vausgabe输出逻辑w
 */

#ifndef SIMULATIONSOBJEKT_H_
#define SIMULATIONSOBJEKT_H_

#include <string>
#include <iostream>
#include <iosfwd>
#include "Global.h"
#include "Simulation.h"

class Simulationsobjekt {
protected:
	static int p_iNextID;
	const int p_iID;
	std::string p_sName;

public:
	Simulationsobjekt();
	explicit Simulationsobjekt(const std::string& Name);
	virtual ~Simulationsobjekt();

    // 把通用接口上提为纯虚（抽象类的关键）
	virtual void vAusgeben(std::ostream& os) const;
    virtual void vSimulieren() = 0;

    std::string sgetName();

    // 禁止复制（拷贝 + 赋值）
    Simulationsobjekt(const Simulationsobjekt&) = delete;
    Simulationsobjekt& operator=(const Simulationsobjekt&) = delete;

    // 按 ID 比较
    bool operator==(const Simulationsobjekt& rhs) const { return p_sName == rhs.p_sName; }

    virtual void vEinlesen(std::istream& is);

    static void vKopf();//打印各项成员变量的表头
};
std::istream& operator>>(std::istream& is, Simulationsobjekt& obj);

std::ostream& operator<<(std::ostream& o, const Simulationsobjekt& f);//构造运算符


#endif /* SIMULATIONSOBJEKT_H_ */
