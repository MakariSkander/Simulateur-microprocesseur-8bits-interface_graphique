#pragma once
// ============================================================
//  CLedIndicator : controle MFC qui dessine une LED (cercle).
//  Version 2 : LED allumee avec halo + reflet, fond reglable.
//  Usage : placer un "Static Text" vide dans la boite de dialogue,
//          puis m_LED[i].SubclassDlgItem(IDC_LED_0 + i, this);
//  Uniquement du dessin : aucune logique processeur ici.
// ============================================================

class CLedIndicator : public CStatic
{
private:
    bool     Etat;
    COLORREF CouleurAllumee;
    COLORREF CouleurEteinte;
    COLORREF CouleurFond;

public:
    CLedIndicator();
    virtual ~CLedIndicator();

public:
    void FixeEtat(bool NouvelEtat);
    bool LireEtat();
    void FixeCouleurs(COLORREF Allumee, COLORREF Eteinte);
    void FixeCouleurFond(COLORREF Fond);

protected:
    afx_msg void OnPaint();
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    DECLARE_MESSAGE_MAP()
};
