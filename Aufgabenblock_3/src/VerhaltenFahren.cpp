/*
 * VerhaltenFahren.cpp
 *
 *  Created on: 2025年11月13日
 *      Author: leonh
 */

#include "VerhaltenFahren.h"
#include "Fahrzeug.h"
#include "Weg.h"
#include "FahrausnahmeStreckenende.h"
#include "vertagt_liste.h"

using namespace std;

VerhaltenFahren::VerhaltenFahren(Weg& weg)
								:Verhalten(weg)
{
	// TODO 自动生成的构造函数存根

}

double VerhaltenFahren::dStrecke(Fahrzeug& fahrzeug, double dt)
{
    bool Ueberholverbot      = p_cWeg.bGetUeberholverbot();
    double AbschnittStrecke  = fahrzeug.dGetAbschnittStrecke();
    double WegLaenge         = p_cWeg.dGetLaenge();
    double ErlaubtGeschw     = fahrzeug.dGetGeschwindigkeit();

    // 本轮理论上最多能走的路程
    double MoeglichStrecke   = ErlaubtGeschw * dt;
    if (MoeglichStrecke < 0.0) MoeglichStrecke = 0.0;

    // 距离路尾还剩多少
    double RestWeg           = WegLaenge - AbschnittStrecke;
    if (RestWeg < 0.0) RestWeg = 0.0;

    // 先只考虑路尾
    double RealStrecke       = std::min(MoeglichStrecke, RestWeg);

    if (Ueberholverbot)
    {

        // 默认：前面没人 → 闸门在 Weg 末尾
        double SchrankePos      = WegLaenge;
        int eigene_position     = fahrzeug.iGetPosition();

        auto& Fahrzeugliste = p_cWeg.lGetFahrzeuge();

        bool found_front    = false;
        int  best_front_pos = 0;

        for (auto& ptr : Fahrzeugliste)
        {
            if (!ptr) continue;
            if (ptr.get() == &fahrzeug) continue;

            // 没油趴窝的 PKW 在这里返回 false，被当空气
            if (!ptr->bBlockiertVerkehr()) continue;

            int pos = ptr->iGetPosition();
            //cout<<pos<<endl;
            if (pos < 0) continue;     // 没分配 position 的车（例如停着的），直接跳过

            // 只考虑真正“在我前面的车”，并找最近的一辆
            if (pos > eigene_position && (!found_front || pos < best_front_pos))
            {
                best_front_pos = pos;
                SchrankePos    = ptr->dGetSchleusentor();

                //cout<<"闸门名称"<<ptr->sgetName()<<endl;
                found_front    = true;
            }
        }

        double RestSchranke = SchrankePos - AbschnittStrecke;
        if (RestSchranke < 0.0) RestSchranke = 0.0;

        // 再用虚拟闸门限制一次
        RealStrecke = std::min(RealStrecke, RestSchranke);
    }

    // 真正更新本路段行驶距离（会顺带更新 Schleusentor）
    fahrzeug.vAddAbschnittStrecke(RealStrecke);

    // 只有“真的到 Weg 末尾”才抛 Streckenende
    if (RestWeg <= MoeglichStrecke && RealStrecke == RestWeg)
    {
        if (p_bout)
        {
            p_bout = false;
            throw FahrausnahmeStreckenende(fahrzeug, p_cWeg);
        }
    }

    return RealStrecke;
}


VerhaltenFahren::~VerhaltenFahren() {
	// TODO 自动生成的析构函数存根
}

