/*
 * FahrausnahmeStreckenende.cpp
 *
 *  Created on: 2025年11月18日
 *      Author: leonh
 */

#include "FahrausnahmeStreckenende.h"
#include "Fahrzeug.h"
#include "Weg.h"

using namespace std;

FahrausnahmeStreckenende::FahrausnahmeStreckenende(Fahrzeug& fahrzeug, Weg& weg)
												  : Fahrausnahme(fahrzeug, weg)
{
	// TODO 自动生成的构造函数存根

}

FahrausnahmeStreckenende::~FahrausnahmeStreckenende() {
	// TODO 自动生成的析构函数存根
}

void FahrausnahmeStreckenende::vBearbeiten()
{
    p_fFahrzeug.vShow();
    cout << "[Streckenende] "
         << p_fFahrzeug.sgetName()
         << " erreicht das Ende von Weg "
         << p_wWeg.sgetName() << " 终点路口: " << p_wWeg.pGetZielKreuzung()->sgetName()
         << "." << endl;

    // 1) 从当前 Weg 上把对应 Fahrzeug 取出来
    std::unique_ptr<Fahrzeug> p_AbgabeAuto = p_wWeg.pAbgabe(p_fFahrzeug);

    if (!p_AbgabeAuto)
    {
        cerr << "[Streckenende] pAbgabe hat nullptr zurueckgegeben! Weg = "
             << p_wWeg.sgetName()
             << ", Fahrzeug = " << p_fFahrzeug.sgetName()
             << endl;
        return;    // 防止后面解引用空指针
    }

    std::string s_FahrzeugName = p_AbgabeAuto->sgetName();

    // 2) 获取 Zielkreuzung，并在 Kreuzung 上处理 Tanken 和 Zufallsweg
    std::shared_ptr<Kreuzung> p_AktuelleKreuzung = p_wWeg.pGetZielKreuzung();
    if (!p_AktuelleKreuzung)
    {
        cerr << "[Streckenende] pGetZielKreuzung() ist nullptr! Weg = "
             << p_wWeg.sgetName()
             << endl;
        return;
    }

    p_AktuelleKreuzung->vTanken(*p_AbgabeAuto);

    std::shared_ptr<Weg> p_NeuerWeg =
        p_AktuelleKreuzung->pZufaelligerWeg(p_wWeg);

    if (!p_NeuerWeg)
    {
        cerr << "[Streckenende] pZufaelligerWeg() ist nullptr! Kreuzung = "
             << p_AktuelleKreuzung->sgetName()
             << endl;
        return;
    }

    // 3) 调试输出：时间、路口、换路信息、车辆
    cout << "ZEIT      : " << dGetZeit() << '\n'
         << "KREUZUNG  : " << p_AktuelleKreuzung->sgetName()
         << " " << p_AktuelleKreuzung->dGetTankInhalt() << '\n'
         << "WECHSEL   : " << p_wWeg.sgetName()
         << " -> "      << p_NeuerWeg->sgetName() << '\n'
         << "FAHRZEUG  : " << s_FahrzeugName << '\n';

    // 4) 把 Fahrzeug auf den neuen Weg setzen（所有权移动）
    p_NeuerWeg->vAnnahme(std::move(p_AbgabeAuto));
}
