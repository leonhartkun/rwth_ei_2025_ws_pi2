/*
 * Weg.h
 *
 *  Created on: 2025年11月10日
 *      Author: leonh
 *  工作记录：5.3 1) 已完成 欲完成2) 并完成weg类的
 *  创建以及lange量的书写 剩余待做
 */

#ifndef WEG_H_
#define WEG_H_

#include "Simulationsobjekt.h"
#include "Tempolimit.h"
#include <list>
#include <memory>
#include <string>
#include <iosfwd>
#include "vertagt_liste.h"

class Fahrzeug;


class Weg : public Simulationsobjekt
{
private:
    double p_dLaenge {0.0};                                   // km
    vertagt::VListe<std::unique_ptr<Fahrzeug>> p_pFahrzeuge;
    //std::list<std::unique_ptr<Fahrzeug>> p_pFahrzeuge {};     // 在路上的车辆
    Tempolimit p_eTempolimit {Tempolimit::Autobahn};          // 默认不限速


public:
    // 构造/析构 & 复制控制
    Weg();                                                     // 标准构造
    Weg(const std::string& name, double laenge,Tempolimit limit = Tempolimit::Autobahn);              // name+长度+可选限速
    virtual ~Weg();

    Weg(const Weg&) = delete;
    Weg& operator=(const Weg&) = delete;

    void vSimulieren() override;                                // 遍历整条 list 模拟
    void vAusgeben(std::ostream& out) const override;           // 先调基类输出，再补充本类字段

    static void vKopf();

    double dGetTempolimit() const;
    double getTempolimit() const;
    double dGetLaenge() const;

    // Weg.h
    void vAnnahme(std::unique_ptr<Fahrzeug> fahrzeug);               // fahrend
    void vAnnahme(std::unique_ptr<Fahrzeug> fahrzeug, double start); // parkend

    std::unique_ptr<Fahrzeug> pAbgabe(const Fahrzeug& fahrzeug);
};

#endif /* WEG_H_ */
