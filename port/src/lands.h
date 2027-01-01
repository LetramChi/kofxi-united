/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* lands.h - the names of the countries, short, from their two letters (ISO 3166). Those that are not here are seen as those letters. */
#ifndef PORT_LANDS_H
#define PORT_LANDS_H
static const char *land_of(const char *two)
{
    static const char lands[] = "AR ARGENTINA|AT AUSTRIA|AU AUSTRALIA|BE BELGIUM|BO BOLIVIA|BR BRAZIL|CA CANADA|CH SWITZERLAND|CL CHILE|CN CHINA|CO COLOMBIA|CR COSTA RICA|CU CUBA|CZ CZECHIA|DE GERMANY|"
        "DK DENMARK|DO DOMINICAN REP.|DZ ALGERIA|EC ECUADOR|EG EGYPT|ES SPAIN|FI FINLAND|FR FRANCE|GB UK|GR GREECE|GT GUATEMALA|HK HONG KONG|HN HONDURAS|HU HUNGARY|ID INDONESIA|IE IRELAND|IL ISRAEL|"
        "IN INDIA|IT ITALY|JP JAPAN|KR KOREA|KW KUWAIT|MA MOROCCO|MO MACAU|MX MEXICO|MY MALAYSIA|NI NICARAGUA|NL NETHERLANDS|NO NORWAY|NZ NEW ZEALAND|PA PANAMA|PE PERU|PH PHILIPPINES|PK PAKISTAN|"
        "PL POLAND|PR PUERTO RICO|PT PORTUGAL|PY PARAGUAY|RO ROMANIA|RU RUSSIA|SA SAUDI ARABIA|SE SWEDEN|SG SINGAPORE|SV EL SALVADOR|TH THAILAND|TN TUNISIA|TR TURKEY|TW TAIWAN|UA UKRAINE|US USA|"
        "UY URUGUAY|VE VENEZUELA|VN VIETNAM|ZA SOUTH AFRICA|";
    static char s[24];
    const char *p = lands;
    int n = 0;

    if (strlen(two) != 2) return "---";
    while (*p && strncmp(p, two, 2)) p = strchr(p, '|') + 1;
    for (p = *p ? p + 3 : two; *p && *p != '|'; ) s[n++] = *p++;
    s[n] = 0;
    return s;
}
#endif
