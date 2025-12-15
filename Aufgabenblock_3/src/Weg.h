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
#include "Kreuzung.h"
#include <list>
#include <memory>
#include <string>
#include <iosfwd>
#include <vector>
#include "vertagt_liste.h"

class Fahrzeug;
class Weg;
class Kreuzung;   // 前置声明
class Fahrzeug;

class Weg : public Simulationsobjekt
{
private:
    double p_dLaenge {0.0}; // km
    int p_iFahrCount {0};
    vertagt::VListe<std::unique_ptr<Fahrzeug>> p_pFahrzeuge;
    //std::list<std::unique_ptr<Fahrzeug>> p_pFahrzeuge {};     // 在路上的车辆
    double p_dTempolimit {0.0};   // km/h，内部统一用 double 保存
    // 默认不限速
    bool p_bUeberholverbot;
    std::weak_ptr<Weg> p_pRueckweg;
    std::weak_ptr<Kreuzung> p_pZielKreuzung;
    std::weak_ptr<Kreuzung> p_pStartKreuzung;

public:
    // 构造/析构 & 复制控制
    Weg(bool Ueberholverbot = true);                                                     // 标准构造
    Weg(const std::string& name,
        double laenge,
        Tempolimit limit = Tempolimit::Autobahn,
        bool ueberholverbot = true);

    Weg(const std::string& name,
        double laenge,
        double tempolimit,
        bool ueberholverbot = true);
virtual ~Weg();

    Weg(const Weg&) = delete;
    Weg& operator=(const Weg&) = delete;

    void vSimulieren() override;                                // 遍历整条 list 模拟
    void vAusgeben(std::ostream& out) const override;           // 先调基类输出，再补充本类字段
    static void vKopf();

    double dGetTempolimit() const;
    double getTempolimit() const;
    double dGetLaenge() const;
    bool bGetUeberholverbot() const;
    vertagt::VListe<std::unique_ptr<Fahrzeug>>& lGetFahrzeuge();
    int iGetFahrCount() const;

    void vAnnahme(std::unique_ptr<Fahrzeug> fahrzeug);               // fahrend
    void vAnnahme(std::unique_ptr<Fahrzeug> fahrzeug, double start); // parkend

    void vSetRueckWeg(const std::shared_ptr<Weg> &rueckweg); //链接回程路
    std::shared_ptr<Weg> pHoleRueckweg() const;
    void vSetZielKreuzung(const std::shared_ptr<Kreuzung> &kreuzung);
    std::shared_ptr<Kreuzung> pGetZielKreuzung() const;
    void vSetStartKreuzung(const std::shared_ptr<Kreuzung> &kreuzung);
    std::shared_ptr<Kreuzung> pGetStartKreuzung() const;
    std::unique_ptr<Fahrzeug> pAbgabe(const Fahrzeug& fahrzeug);

    void vShow(int koordinaten_anzahl, const std::vector<int>& point_vector) const;

};
#endif /* WEG_H_ */
