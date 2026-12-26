/*
 * YERITH_TABLEAUX_DE_BORDS_analyse_comparee_jour_semaine.cpp
 *
 *      Author: Pr. Prof. Dr.-Ing. Xavier Noundou
 */


#include "../yerith-erp-tableaux-de-bord-window.hpp"


#include "src/yerith-erp-windows.hpp"

#include "src/users/yerith-erp-users.hpp"

#include "src/process/yerith-erp-process.hpp"

#include "src/utils/yerith-erp-logger.hpp"

#include "src/utils/yerith-erp-config.hpp"

#include "src/utils/yerith-erp-map-COMPLEX-ITEM.hpp"

#include "src/utils/yerith-erp-utils.hpp"


#include <unistd.h>

#include <QtWidgets/QFileDialog>

#include <QtCore/QDateTime>

#include <QtCore/QMapIterator>

#include <QtCore/QtMath>

#include <QtCore/QPair>

#include <QtSql/QSqlQuery>

#include <QtSql/QSqlError>





void YerithTableauxDeBordWindow::analyse_comparee_jour_semaine_VENTES_BENEFICES()
{
    _logger->log("analyse_comparee_jour_semaine_VENTES_BENEFICES");

    if (dateEdit_chiffre_daffaire_jour_semaine_fin->date() <
            dateEdit_chiffre_daffaire_jour_semaine_debut->date())
    {
        YerithQMessageBox::warning(this,
                                   QObject::tr
                                   ("évolution du chiffre d'affaire"),
                                   QObject::tr
                                   ("Le jour de 'début' doit être "
                                    "antérieur au jour de la 'fin' !"));
        return;
    }

    QMap<int, double> dayOfWeek__TO__businessturnover;

    QMap<int, double> dayOfWeek__TO__PROFITS;

    qint64 dates_range =
                    dateEdit_chiffre_daffaire_jour_semaine_debut->date().
                    daysTo(dateEdit_chiffre_daffaire_jour_semaine_fin->date()) + 1;


    QString string_chiffre_daffaire_semaine_query;

    QString string_benefice_semaine_query;

    int current_day_of_week;

    QSqlQuery qsql_query;

    QDateTime current_day_date =
                    dateEdit_chiffre_daffaire_jour_semaine_debut->dateTime();

    double a_temp_day_of_week_business_turnover = 0.0;

    double a_temp_day_of_week_PROFIT = 0.0;

    double current_day_business_turnover = 0.0;

    double current_day_PROFIT = 0.0;

    int current_query_size;

    qint64 i = 0;

    bool filtreActif = false;

    QString AUCUN_FILTRE(QObject::tr("aucun filtre !"));

    QString yerithFiltre;

    QString databaseTableColumn;

    QString
    comboBoxEvolutionObjetsCurrentText(comboBox_evolution_objets->currentText
                                       ());

    QString
    textFromLineEditEvolutionSujets
    (comboBox_evolution_objets_value->currentText());

    do
    {
        current_day_of_week = current_day_date.date().dayOfWeek();

        string_chiffre_daffaire_semaine_query =
                        QString("SELECT (%1 - %2) FROM %3 WHERE %4='%5'").arg
                        (YerithDatabaseTableColumn::MONTANT_TOTAL_VENTE,
                         YerithDatabaseTableColumn::MONTANT_TVA, YerithDatabase::STOCKS_VENDU,
                         YerithDatabaseTableColumn::DATE_VENTE,
                         DATE_TO_DB_FORMAT_STRING(current_day_date));

        string_benefice_semaine_query =
                        QString("SELECT %1 FROM %2 WHERE %3='%4'").arg
                        (YerithDatabaseTableColumn::MARGE_BENEFICIAIRE,
                         YerithDatabase::STOCKS_VENDU, YerithDatabaseTableColumn::DATE_VENTE,
                         DATE_TO_DB_FORMAT_STRING(current_day_date));


        string_chiffre_daffaire_semaine_query.append(QString
                                                     (" AND %1 = '%2'").arg
                                                     (YerithDatabaseTableColumn::LOCALISATION,
                                                      _current_succursale_STRING));


        string_benefice_semaine_query.append(QString(" AND %1 = '%2'").arg
                                             (YerithDatabaseTableColumn::
                                              LOCALISATION,
                                              _current_succursale_STRING));


        bool filtreActif = false;

        AUCUN_FILTRE = QObject::tr("aucun filtre !");

        yerithFiltre.clear();

        databaseTableColumn.clear();

        comboBoxEvolutionObjetsCurrentText =
                        comboBox_evolution_objets->currentText();

        textFromLineEditEvolutionSujets =
                        comboBox_evolution_objets_value->currentText();


        if (YerithUtils::isEqualCaseInsensitive
                (comboBoxEvolutionObjetsCurrentText,
                 YerithTableauxDeBordWindow::OBJET_CAISSIERS))
        {
            filtreActif = true;

            yerithFiltre.append(QObject::tr("filtre: %1 = %2").arg
                                (YerithTableauxDeBordWindow::OBJET_CAISSIERS,
                                 textFromLineEditEvolutionSujets));

            databaseTableColumn = YerithDatabaseTableColumn::NOM_CAISSIER;
        }
        else if (YerithUtils::isEqualCaseInsensitive
                 (comboBoxEvolutionObjetsCurrentText,
                  YerithTableauxDeBordWindow::OBJET_CATEGORIES))
        {
            filtreActif = true;

            yerithFiltre.append(QObject::tr("filtre: %1 = %2").arg
                                (YerithTableauxDeBordWindow::OBJET_CATEGORIES,
                                 textFromLineEditEvolutionSujets));

            databaseTableColumn = YerithDatabaseTableColumn::CATEGORIE;
        }
        else if (YerithUtils::isEqualCaseInsensitive
                 (comboBoxEvolutionObjetsCurrentText,
                  YerithTableauxDeBordWindow::OBJET_CLIENTS))
        {
            filtreActif = true;

            yerithFiltre.append(QObject::tr("filtre: %1 = %2").arg
                                (YerithTableauxDeBordWindow::OBJET_CLIENTS,
                                 textFromLineEditEvolutionSujets));

            databaseTableColumn =
                            YerithDatabaseTableColumn::NOM_ENTREPRISE_CLIENT;

        }
        else if (YerithUtils::isEqualCaseInsensitive
                 (comboBoxEvolutionObjetsCurrentText,
                  YerithTableauxDeBordWindow::OBJET_ARTICLES))
        {
            if (textFromLineEditEvolutionSujets.isEmpty())
            {
                filtreActif = false;

                yerithFiltre.append(AUCUN_FILTRE);
            }
            else
            {
                filtreActif = true;

                yerithFiltre.append(QObject::tr("filtre: %1 = %2").arg
                                    (YerithTableauxDeBordWindow::
                                     OBJET_ARTICLES,
                                     textFromLineEditEvolutionSujets));

                databaseTableColumn = YerithDatabaseTableColumn::DESIGNATION;
            }
        }
        else if (YerithUtils::isEqualCaseInsensitive
                 (comboBoxEvolutionObjetsCurrentText,
                  YerithTableauxDeBordWindow::OBJET_FOURNISSEURS))
        {

            filtreActif = true;

            yerithFiltre.append(QObject::tr("filtre: %1 = %2").arg
                                (YerithTableauxDeBordWindow::
                                 OBJET_FOURNISSEURS,
                                 textFromLineEditEvolutionSujets));

            databaseTableColumn =
                            YerithDatabaseTableColumn::NOM_ENTREPRISE_FOURNISSEUR;

        }
        else if (YerithUtils::isEqualCaseInsensitive
                 (comboBoxEvolutionObjetsCurrentText,
                  YerithTableauxDeBordWindow::OBJET_QUARTIER))
        {

            filtreActif = true;

            yerithFiltre.append(QObject::tr("filtre: %1 = %2").arg
                                (YerithTableauxDeBordWindow::OBJET_QUARTIER,
                                 textFromLineEditEvolutionSujets));

            databaseTableColumn =
                            YerithDatabaseTableColumn::QUARTIER_ENTREPRISE_CLIENT;

        }
        else if (YerithUtils::isEqualCaseInsensitive
                 (comboBoxEvolutionObjetsCurrentText,
                  YerithTableauxDeBordWindow::OBJET_VILLES))
        {

            filtreActif = true;

            yerithFiltre.append(QObject::tr("filtre: %1 = %2").arg
                                (YerithTableauxDeBordWindow::OBJET_VILLES,
                                 textFromLineEditEvolutionSujets));

            databaseTableColumn =
                            YerithDatabaseTableColumn::VILLE_ENTREPRISE_CLIENT;

        }
        else if (YerithUtils::isEqualCaseInsensitive
                 (comboBoxEvolutionObjetsCurrentText,
                  YerithTableauxDeBordWindow::OBJET_REGIONS_ETATS))
        {

            filtreActif = true;

            yerithFiltre.append(QObject::tr("filtre: %1 = %2").arg
                                (YerithTableauxDeBordWindow::
                                 OBJET_REGIONS_ETATS,
                                 textFromLineEditEvolutionSujets));

            databaseTableColumn =
                            YerithDatabaseTableColumn::REGION_ETAT_ENTREPRISE_CLIENT;

        }

        //              qDebug() << QString("databaseTableColumn: %1, currentTextFromComboBoxEvolutionSujets: %2")
        //                                              .arg(databaseTableColumn, comboBox_evolution_objets->currentText());

        if (true == filtreActif)
        {
            if (textFromLineEditEvolutionSujets.isEmpty())
            {
                YerithQMessageBox::warning(this,
                                           QObject::tr
                                           ("paramètre manquant"),
                                           QObject::tr
                                           ("Vous devez spécifier un paramètre dans "
                                            "le champs de texte 'nom' !"));
                return;
            }
            else
            {
                if (!databaseTableColumn.isEmpty())
                {
                    string_benefice_semaine_query.append(QString
                                                         (" AND %1='%2'").arg
                                                         (databaseTableColumn,
                                                          textFromLineEditEvolutionSujets));

                    string_chiffre_daffaire_semaine_query.append(QString
                                                                 (" AND %1='%2'").
                                                                 arg
                                                                 (databaseTableColumn,
                                                                  textFromLineEditEvolutionSujets));
                }
            }
        }

//              qDebug() << "++ string_achats_semaine_query: " << string_achats_semaine_query;

        qsql_query.clear();

        current_query_size =
                        YerithUtils::execQuery(qsql_query, string_benefice_semaine_query);

        if (current_query_size > 0)
        {
            while (qsql_query.next())
            {
                current_day_PROFIT = qsql_query.value(0).toDouble();

                QString STRING_current_day_of_week =
                                YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT
                                (current_day_of_week);

                if (!YerithUtils::isEqualCaseInsensitive
                        (YerithUtils::EMPTY_STRING, STRING_current_day_of_week))
                {
                    a_temp_day_of_week_PROFIT =
                                    dayOfWeek__TO__PROFITS[current_day_of_week];

                    dayOfWeek__TO__PROFITS.insert(current_day_of_week,
                                                  current_day_PROFIT +
                                                  a_temp_day_of_week_PROFIT);
                }
            }
        }

//              qDebug() << "++ string_chiffre_daffaire_semaine_query: " << string_chiffre_daffaire_semaine_query;

        qsql_query.clear();

        current_query_size =
                        YerithUtils::execQuery(qsql_query,
                                               string_chiffre_daffaire_semaine_query);

        if (current_query_size > 0)
        {
            while (qsql_query.next())
            {
                current_day_business_turnover =
                                qsql_query.value(0).toDouble();

                QString STRING_current_day_of_week =
                                YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT
                                (current_day_of_week);

                if (!YerithUtils::isEqualCaseInsensitive
                        (YerithUtils::EMPTY_STRING, STRING_current_day_of_week))
                {
                    a_temp_day_of_week_business_turnover =
                                    dayOfWeek__TO__businessturnover[current_day_of_week];

                    dayOfWeek__TO__businessturnover.insert(current_day_of_week,
                                                           current_day_business_turnover
                                                           +
                                                           a_temp_day_of_week_business_turnover);
                }
            }
        }

        current_day_date = current_day_date.addDays(1);

        ++i;
    }
    while (i < dates_range);

    //qDebug() << dayOfWeek__TO__PROFITS
    //qDebug() << dayOfWeek__TO__businessturnover;

    _reportTexFileEndString.clear();


    if (YerithMainWindow::LANGUE_ANGLAISE)
    {
        _reportTexFileEndString
            .append(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                        (QObject::tr("Details in %1:")
                            .arg(YerithERPConfig::currency)));
    }
    else
    {
        _reportTexFileEndString
            .append(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                        (QObject::tr("Détails en %1:")
                            .arg(YerithERPConfig::currency)));
    }


    _reportTexFileEndString.prepend("\\textbf{").append("}\n");
    _reportTexFileEndString.append("\\begin{enumerate}[1.]\n");

    //Fill in the PDF file which amount of money for each day of week.

    double somme_totale_ventes_jour_semaine = 0.0;

    QMap<int, QString> ventes_info;

    QMapIterator<int, double> it_ventes(dayOfWeek__TO__businessturnover);

    while (it_ventes.hasNext())
    {
        it_ventes.next();

        somme_totale_ventes_jour_semaine += it_ventes.value();

        if (YerithMainWindow::LANGUE_ANGLAISE)
        {
            ventes_info.insert(it_ventes.key(),
                               QString("\\item \\textbf{%1}: sales $\\rightarrow %2$, ")
                                .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                        (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT(it_ventes.key())),
                                     YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                        (GET_CURRENCY_STRING_NUM(it_ventes.value()))));
        }
        else
        {
            ventes_info.insert(it_ventes.key(),
                               QString("\\item \\textbf{%1}: ventes $\\rightarrow %2$, ")
                                .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                        (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT(it_ventes.key())),
                                   YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                        (GET_CURRENCY_STRING_NUM(it_ventes.value()))));
        }
    }

    for (uint j = 1; j <= 7; ++j)
    {
        if (!ventes_info.contains(j))
        {
//                      QDEBUG_STRING_OUTPUT_2_N("j - VENTES 0", j);

            if (YerithMainWindow::LANGUE_ANGLAISE)
            {
                ventes_info.insert(j,
                                   QString("\\item \\textbf{%1}: sales $\\rightarrow %2$, ")
                                    .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                            (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT(j)),
                                         GET_CURRENCY_STRING_NUM(0.0)));
            }
            else
            {
                ventes_info.insert(j,
                                   QString("\\item \\textbf{%1}: ventes $\\rightarrow %2$, ")
                                    .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                            (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT(j)),
                                         GET_CURRENCY_STRING_NUM(0.0)));
            }

        }
    }

//      qDebug() << "VENTES ventes_info: " << ventes_info;

//      QDEBUG_STRING_OUTPUT_2_N("somme_totale_ventes_jour_semaine", somme_totale_ventes_jour_semaine);

    double somme_totale_benefices_jour_semaine = 0.0;

    QString current_complete_string_benefice_info;

    QString current_prefix_string_benefice_info;


    QMapIterator<int, double> it_benefices(dayOfWeek__TO__PROFITS);

    QList<uint> benefices_jours_semaines_presents;

    for (uint j = 1; j <= 7; ++j)
    {
        if (it_benefices.hasNext())
        {
            it_benefices.next();

            somme_totale_benefices_jour_semaine += it_benefices.value();

            current_prefix_string_benefice_info =
                ventes_info.value(it_benefices.key());

            if (!current_prefix_string_benefice_info.isEmpty())
            {
                benefices_jours_semaines_presents.append(it_benefices.key());

                if (YerithMainWindow::LANGUE_ANGLAISE)
                {
                    current_complete_string_benefice_info =
                        current_prefix_string_benefice_info
                            .append(QString("profits $\\rightarrow %1$\n")
                                     .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                            (GET_CURRENCY_STRING_NUM(it_benefices.value()))));
                }
                else
                {
                    current_complete_string_benefice_info =
                        current_prefix_string_benefice_info
                            .append(QString("profits $\\rightarrow %1$\n")
                                     .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                            (GET_CURRENCY_STRING_NUM(it_benefices.value()))));
                }


                ventes_info.insert(it_benefices.key(),
                                   current_complete_string_benefice_info);
            }
        }
    }

//              qDebug() << "VENTES - BENEFICES COMPLETES I, ventes_info: " << ventes_info;

    for (uint j = 1; j <= 7; ++j)
    {
        if (!benefices_jours_semaines_presents.contains(j))
        {
//                      QDEBUG_STRING_OUTPUT_2_N("!achats_jours_semaines_presents.contains(j)", j);

            if (!ventes_info.contains(j))
            {
                if (YerithMainWindow::LANGUE_ANGLAISE)
                {
                    current_complete_string_benefice_info =
                        QString("\\item \\textbf{%1}: sales $\\rightarrow %2$, profit $\\rightarrow %3$\n")
                            .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                    (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT(j)),
                        GET_CURRENCY_STRING_NUM(0.0),
                        GET_CURRENCY_STRING_NUM(0.0));
                }
                else
                {
                    current_complete_string_benefice_info =
                        QString("\\item \\textbf{%1}: ventes $\\rightarrow %2$, bénéfice $\\rightarrow %3$\n")
                            .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                    (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT(j)),
                        GET_CURRENCY_STRING_NUM(0.0),
                        GET_CURRENCY_STRING_NUM(0.0));
                }
            }
            else
            {
                current_prefix_string_benefice_info = ventes_info.value(j);

                if (YerithMainWindow::LANGUE_ANGLAISE)
                {
                    current_complete_string_benefice_info =
                        QString("%1 profit $\\rightarrow %2$\n")
                            .arg(current_prefix_string_benefice_info,
                                 GET_CURRENCY_STRING_NUM(0.0));
                }
                else
                {
                   current_complete_string_benefice_info =
                        QString("%1 bénéfice $\\rightarrow %2$\n")
                            .arg(current_prefix_string_benefice_info,
                                 GET_CURRENCY_STRING_NUM(0.0));
                }

            }

            ventes_info.insert(j, current_complete_string_benefice_info);
        }
    }

    for (uint j = 1; j <= 7; ++j)
    {
        _reportTexFileEndString.append(ventes_info.value(j));
    }

//      qDebug() << "VENTES-ACHATS-COMPLETE ventes_achats_info: " << ventes_achats_info;

    _reportTexFileEndString.append("\\end{enumerate}\n");

    QMap<int, QString> barItems;

    double MAX_AMOUNT_VENTES_BENEFICES = somme_totale_benefices_jour_semaine +
                                         somme_totale_ventes_jour_semaine;

    double ratio_ventes = 0.0;

    double ratio_benefices = 0.0;

    const int TICKS = 100;

    const double MAX_RATIO = 900.0;

    it_ventes.toFront();

    while (it_ventes.hasNext())
    {
        it_ventes.next();

        ratio_ventes =
                        (it_ventes.value() * MAX_RATIO) / MAX_AMOUNT_VENTES_BENEFICES;

        barItems.insert(it_ventes.key(),
                        QString("\\baritem{%1}{%2}{gray}\n").arg
                        (YerithUtils::LATEX_IN_OUT_handleForeignAccents
                         (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT
                          (it_ventes.key())), QString::number(ratio_ventes,
                                                              'f', 2)));
    }

    for (uint k = 1; k <= 7; ++k)
    {
        if (!barItems.contains(k))
        {
            barItems.insert(k,
                            QString("\\baritem{%1}{0}{gray}\n").arg
                            (YerithUtils::LATEX_IN_OUT_handleForeignAccents
                             (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT
                              (k))));
        }
    }

//              QDEBUG_QSTRINGLIST_OUTPUT("barItems - VENTES", barItems.values().join(" "));

    it_benefices.toFront();

    QString sub_bar_benefice;

    while (it_benefices.hasNext())
    {
        it_benefices.next();

        ratio_benefices =
                        (it_benefices.value() * MAX_RATIO) / MAX_AMOUNT_VENTES_BENEFICES;

        sub_bar_benefice =
                        QString(" \\subbaritem{}{%1}{purplish}\n").arg(QString::number
                                                                       (ratio_benefices,
                                                                        'f', 2));

        if (barItems.contains(it_benefices.key()))
        {
            barItems.insert(it_benefices.key(),
                            QString("%1%2").arg(barItems.
                                                value(it_benefices.key()),
                                                sub_bar_benefice));
        }
    }

    for (uint k = 1; k <= 7; ++k)
    {
        if (!barItems.contains(k))
        {
            sub_bar_benefice = QString(" \\subbaritem{}{0}{purplish}\n");

            barItems.insert(k, QString("%1%2").arg(barItems.value(k),
                                                   sub_bar_benefice));
        }
    }

//      qDebug() << "++ barItems: " << barItems.values().join(YerithUtils::EMPTY_STRING);

    QProcess aProcess;

    aProcess.setWorkingDirectory(YerithERPConfig::temporaryFilesDir);

    QString texDocument;
    texDocument.append(YerithUtils::_1a_tex);


    texDocument.replace("YERITHBARPERGROUP", "");
    texDocument.replace("YERITHBARITEMS",
                        barItems.values().join(YerithUtils::EMPTY_STRING));
    texDocument.replace("YERITHTICKS", QString::number(TICKS));


    if (YerithMainWindow::LANGUE_ANGLAISE)
    {
        texDocument.replace("YERITHLEGENDANALYSECOMPAREE",
                            "\\diagLegenditem{Ratio of days of week profits.}{purplish}");

        texDocument.replace("YERITHDIAGRAMMETITRE",
                            "Ratio of days of week income.");

        texDocument.replace("YERITHNIVEAUCHIFFREAFFAIRE", "Income Level");
    }
    else
    {
        texDocument.replace("YERITHLEGENDANALYSECOMPAREE",
                            "\\diagLegenditem{Ratio des bénéfices jour--semaine.}{purplish}");

        texDocument.replace("YERITHDIAGRAMMETITRE",
                            "Ratio du chiffre d'affaire jour--semaine.");

        texDocument.replace("YERITHNIVEAUCHIFFREAFFAIRE",
                            "Niveau du chiffre d'affaire");
    }


    QString fileName1(YerithERPConfig::temporaryFilesDir + "/1a.tex");

    QFile tmpFile1(fileName1);

    if (tmpFile1.open(QFile::WriteOnly))
    {
        tmpFile1.write(texDocument.toUtf8());
    }
    tmpFile1.close();

    YerithInfoEntreprise &infoEntreprise = _allWindows->getInfoEntreprise();

    QString texDocument2;


    if (YerithMainWindow::LANGUE_ANGLAISE)
    {
        texDocument2.append(YerithUtils::EN_bar_diag_tex);
    }
    else
    {
        texDocument2.append(YerithUtils::FR_bar_diag_tex);
    }


    QString factureDate(YerithUtils::LATEX_IN_OUT_handleForeignAccents(infoEntreprise.getVille_LATEX()));

    YerithUtils::getCurrentLocaleDate(factureDate);

    QString longDateDebut;
    QString longDateFin;


    if (YerithMainWindow::LANGUE_ANGLAISE)
    {
        longDateDebut =
        QString("'%1'").arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                            (YerithUtils::englishLocale.toString
                             (dateEdit_chiffre_daffaire_jour_semaine_debut->date())));

        longDateFin =
        QString("'%1'").arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                            (YerithUtils::englishLocale.toString
                             (dateEdit_chiffre_daffaire_jour_semaine_fin->date())));
    }
    else
    {
        longDateDebut =
        QString("'%1'").arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                            (YerithUtils::frenchLocale.toString
                             (dateEdit_chiffre_daffaire_jour_semaine_debut->date())));

        longDateFin =
        QString("'%1'").arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                            (YerithUtils::frenchLocale.toString
                             (dateEdit_chiffre_daffaire_jour_semaine_fin->date())));
    }

    //qDebug() << "++ type fact. rapports - chiffe affaire: " << YerithConfig::typeOfFacturation;


    texDocument2.replace("YERITHPAPERSPEC", "a4paper");

    if (YerithUtils::isEqualCaseInsensitive(comboBoxEvolutionObjetsCurrentText,
                                            YerithTableauxDeBordWindow::OBJET_CAISSIERS)  ||
        YerithUtils::isEqualCaseInsensitive(comboBoxEvolutionObjetsCurrentText,
                                            YerithTableauxDeBordWindow::OBJET_CATEGORIES) ||
        YerithUtils::isEqualCaseInsensitive(comboBoxEvolutionObjetsCurrentText,
                                            YerithTableauxDeBordWindow::OBJET_CLIENTS))
    {
        if (textFromLineEditEvolutionSujets.isEmpty())
        {
            yerithFiltre.clear();
            yerithFiltre.append(QObject::tr("aucun filtre !"));
        }
    }
    else
    {
        yerithFiltre = YerithUtils::LATEX_IN_OUT_handleForeignAccents(yerithFiltre);
    }

    texDocument2.replace("YERITHMENTION", "");

    texDocument2.replace("YERITHFILTRE",
                         yerithFiltre.prepend("''").append("''"));

    texDocument2.replace("YERITHCHIFFREAFFAIREDATEDEBUT", longDateDebut);
    texDocument2.replace("YERITHCHIFFREAFFAIREDATEFIN", longDateFin);
    texDocument2.replace("YERITHCHARTFIN", _reportTexFileEndString);

    texDocument2.replace("YERITHENTREPRISE",
                         infoEntreprise.getNomCommercial_LATEX());

    texDocument2.replace("YERITHACTIVITESENTREPRISE",
                         infoEntreprise.getSecteursActivitesTex());

    texDocument2.replace("YERITHBOITEPOSTALE",
                         infoEntreprise.getBoitePostal());

    texDocument2.replace("YERITHVILLE", infoEntreprise.getVille_LATEX());
    texDocument2.replace("YERITHPAYS", infoEntreprise.getPaysTex());
    texDocument2.replace("YERITHEMAIL", infoEntreprise.getEmail_LATEX());
    texDocument2.replace("YERITHTELEPHONE", infoEntreprise.getTelephone());
    texDocument2.replace("YERITHDATE", factureDate);

    texDocument2.replace("YERITHNOMUTILISATEUR",
                         QString("%1 %2")
                            .arg(YerithUtils::getAllWindows()->getUser()->titreTex(),
                                 YerithUtils::getAllWindows()->getUser()->nom_completTex()));

    texDocument2.replace("YERITHSUCCURSALE",
                         YerithUtils::LATEX_IN_OUT_handleForeignAccents
                            (YerithERPConfig::THIS_SITE_LOCALISATION_NAME));

    texDocument2.replace("YERITHHEUREDIMPRESSION", CURRENT_TIME);

    texDocument2.replace("YERITHCOMPTEBANCAIRENR",
                         infoEntreprise.getNumeroCompteBancaire());

    texDocument2.replace("YERITHCONTRIBUABLENR",
                         infoEntreprise.getNumeroDeContribuable());

    texDocument2.replace("YERITHAGENCECOMPTEBANCAIRE",
                         infoEntreprise.getAgenceCompteBancaireTex());

    texDocument2.replace("1a.tex", fileName1);


    if (YerithMainWindow::LANGUE_ANGLAISE)
    {
        texDocument2.replace("YERITHTITREDOCUMENT",
                             QString("Chart illustrating days of week income from %1 to %2.")
                                .arg(longDateDebut,
                                     longDateFin));
    }
    else
    {
        texDocument2.replace("YERITHTITREDOCUMENT",
                             QString("Diagramme r\\'epr\\'esentatif des chiffres"
                                     " d'affaire par jour de la semaine du %1 au %2.")
                                .arg(longDateDebut,
                                     longDateFin));
    }


    //qDebug() << "++ test: " << texDocument2;

    YerithUtils::LATEX_IN_OUT_handleForeignAccents(texDocument2);


    QString fileName(FILE_NAME_USERID_CURRENT_TIME("evolution-chiffre-affaire-jour-semaine"));

    fileName.append(".");

    QString tmpFilePrefix(YerithERPConfig::temporaryFilesDir + "/" + fileName);

    QFile tmpFile(tmpFilePrefix + "tex");

    if (tmpFile.open(QFile::WriteOnly))
    {
        tmpFile.write(texDocument2.toUtf8());
    }

    tmpFile.close();

//qDebug() << "++ tmpFile: " << tmpFile.fileName();

    QStringList progArguments;

    QString texRm(tmpFile.fileName().remove(".tex"));

    progArguments << texRm;

//          qDebug() << "++ file name to latex compile bar diag: " << texRm;

    aProcess.start(YerithERPConfig::pathToLatex(), progArguments);
    aProcess.waitForFinished(-1);

    progArguments.clear();
    progArguments << QString("%1.dvi").arg(texRm);

    aProcess.start(YerithERPConfig::pathToDvips(), progArguments);
    aProcess.waitForFinished(-1);

    progArguments.clear();
    progArguments << QString("-dALLOWPSTRANSPARENCY");
    progArguments << QString("%1.ps").arg(texRm);
    progArguments << QString("%1.pdf").arg(texRm);

    aProcess.start(YerithERPConfig::pathToPs2Pdf(), progArguments);
    aProcess.waitForFinished(-1);

    progArguments.clear();
    progArguments << tmpFilePrefix + "pdf";

//          qDebug() << "++ test it: " << tmpFilePrefix + "pdf";

    aProcess.startDetached(YerithERPConfig::pathToPdfReader, progArguments);

//qDebug() << "\texit status evince: " << _aProcess->exitStatus();
}


//#################### #################### -------------- #################### ####################


void YerithTableauxDeBordWindow::analyse_comparee_jour_semaine_ACHATS_VENTES()
{
    _logger->log("analyse_comparee_jour_semaine_ACHATS_VENTES");

    if (dateEdit_chiffre_daffaire_jour_semaine_fin->date() <
            dateEdit_chiffre_daffaire_jour_semaine_debut->date())
    {
        YerithQMessageBox::warning(this,
                                   QObject::tr
                                   ("évolution du chiffre d'affaire"),
                                   QObject::tr
                                   ("Le jour de 'début' doit être "
                                    "antérieur au jour de la 'fin' !"));
        return;
    }

    QMap<int, double> dayOfWeek__TO__purchases;

    QMap<int, double> dayOfWeek__TO__businessturnover;

    qint64 dates_range =
                    dateEdit_chiffre_daffaire_jour_semaine_debut->date().
                    daysTo(dateEdit_chiffre_daffaire_jour_semaine_fin->date()) + 1;


    QString string_achats_semaine_query;

    QString string_chiffre_daffaire_semaine_query;

    int current_day_of_week;

    QSqlQuery qsql_query;

    QDateTime current_day_date =
                    dateEdit_chiffre_daffaire_jour_semaine_debut->dateTime();

    double a_temp_day_of_week_purchases = 0.0;

    double a_temp_day_of_week_business_turnover = 0.0;

    double current_day_purchases = 0.0;

    double current_day_business_turnover = 0.0;

    int current_query_size;

    qint64 i = 0;

    bool filtreActif = false;

    QString AUCUN_FILTRE(QObject::tr("aucun filtre !"));

    QString yerithFiltre;

    QString databaseTableColumn;

    QString comboBoxEvolutionObjetsCurrentText(comboBox_evolution_objets->currentText());

    QString textFromLineEditEvolutionSujets(comboBox_evolution_objets_value->currentText());


    if (YerithUtils::isEqualCaseInsensitive(comboBoxEvolutionObjetsCurrentText,
                                            YerithTableauxDeBordWindow::OBJET_CAISSIERS))
    {
        filtreActif = true;

        yerithFiltre.append(QObject::tr("filtre: %1 = %2").
                            arg(YerithTableauxDeBordWindow::OBJET_CAISSIERS,
                                textFromLineEditEvolutionSujets));

        databaseTableColumn = YerithDatabaseTableColumn::NOM_CAISSIER;
    }
    else if (YerithUtils::isEqualCaseInsensitive
             (comboBoxEvolutionObjetsCurrentText,
              YerithTableauxDeBordWindow::OBJET_CATEGORIES))
    {
        filtreActif = true;

        yerithFiltre.append(QObject::tr("filtre: %1 = %2").
                            arg(YerithTableauxDeBordWindow::OBJET_CATEGORIES,
                                textFromLineEditEvolutionSujets));

        databaseTableColumn = YerithDatabaseTableColumn::CATEGORIE;
    }
    else if (YerithUtils::isEqualCaseInsensitive
             (comboBoxEvolutionObjetsCurrentText,
              YerithTableauxDeBordWindow::OBJET_CLIENTS))
    {
        filtreActif = true;

        yerithFiltre.append(QObject::tr("filtre: %1 = %2").
                            arg(YerithTableauxDeBordWindow::OBJET_CLIENTS,
                                textFromLineEditEvolutionSujets));

        databaseTableColumn = YerithDatabaseTableColumn::NOM_ENTREPRISE_CLIENT;

    }
    else if (YerithUtils::isEqualCaseInsensitive
             (comboBoxEvolutionObjetsCurrentText,
              YerithTableauxDeBordWindow::OBJET_ARTICLES))
    {
        filtreActif = true;

        yerithFiltre.append(QObject::tr("filtre: %1 = %2").arg
                            (YerithTableauxDeBordWindow::OBJET_ARTICLES,
                             textFromLineEditEvolutionSujets));

        databaseTableColumn = YerithDatabaseTableColumn::DESIGNATION;
    }
    else if (YerithUtils::isEqualCaseInsensitive
             (comboBoxEvolutionObjetsCurrentText,
              YerithTableauxDeBordWindow::OBJET_FOURNISSEURS))
    {

        filtreActif = true;

        yerithFiltre.append(QObject::tr("filtre: %1 = %2").arg
                            (YerithTableauxDeBordWindow::OBJET_FOURNISSEURS,
                             textFromLineEditEvolutionSujets));

        databaseTableColumn =
                        YerithDatabaseTableColumn::NOM_ENTREPRISE_FOURNISSEUR;

    }
    else if (YerithUtils::isEqualCaseInsensitive
             (comboBoxEvolutionObjetsCurrentText,
              YerithTableauxDeBordWindow::OBJET_QUARTIER))
    {
        filtreActif = true;

        yerithFiltre.append(QObject::tr("filtre: %1 = %2").arg
                            (YerithTableauxDeBordWindow::OBJET_QUARTIER,
                             textFromLineEditEvolutionSujets));

        databaseTableColumn = YerithDatabaseTableColumn::QUARTIER_ENTREPRISE_CLIENT;
    }
    else if (YerithUtils::isEqualCaseInsensitive
             (comboBoxEvolutionObjetsCurrentText,
              YerithTableauxDeBordWindow::OBJET_VILLES))
    {

        filtreActif = true;

        yerithFiltre.append(QObject::tr("filtre: %1 = %2").
                            arg(YerithTableauxDeBordWindow::OBJET_VILLES,
                                textFromLineEditEvolutionSujets));

        databaseTableColumn =
                        YerithDatabaseTableColumn::VILLE_ENTREPRISE_CLIENT;

    }
    else if (YerithUtils::isEqualCaseInsensitive
             (comboBoxEvolutionObjetsCurrentText,
              YerithTableauxDeBordWindow::OBJET_REGIONS_ETATS))
    {

        filtreActif = true;

        yerithFiltre.append(QObject::tr("filtre: %1 = %2").arg
                            (YerithTableauxDeBordWindow::OBJET_REGIONS_ETATS,
                             textFromLineEditEvolutionSujets));

        databaseTableColumn =
                        YerithDatabaseTableColumn::REGION_ETAT_ENTREPRISE_CLIENT;

    }

    //              qDebug() << QString("databaseTableColumn: %1, currentTextFromComboBoxEvolutionSujets: %2")
    //                                              .arg(databaseTableColumn, comboBox_evolution_objets->currentText());


    do
    {
        current_day_of_week = current_day_date.date().dayOfWeek();

        string_achats_semaine_query =
                        QString("SELECT (%1 * %2) FROM %3 WHERE %4='%5'").arg
                        (YerithDatabaseTableColumn::PRIX_DACHAT,
                         YerithDatabaseTableColumn::QUANTITE_TOTALE, YerithDatabase::ACHATS,
                         YerithDatabaseTableColumn::DATE_ENTREE,
                         DATE_TO_DB_FORMAT_STRING(current_day_date));


        string_chiffre_daffaire_semaine_query =
                        QString("SELECT (%1 - %2) FROM %3 WHERE %4='%5'").arg
                        (YerithDatabaseTableColumn::MONTANT_TOTAL_VENTE,
                         YerithDatabaseTableColumn::MONTANT_TVA, YerithDatabase::STOCKS_VENDU,
                         YerithDatabaseTableColumn::DATE_VENTE,
                         DATE_TO_DB_FORMAT_STRING(current_day_date));


        if (true == filtreActif)
        {
            if (textFromLineEditEvolutionSujets.isEmpty())
            {
                YerithQMessageBox::warning(this,
                                           QObject::tr
                                           ("paramètre manquant"),
                                           QObject::tr
                                           ("Vous devez spécifier un paramètre dans "
                                            "le champs de texte 'nom' !"));
                return;
            }
            else
            {
                if (!databaseTableColumn.isEmpty())
                {
                    string_achats_semaine_query.append(QString
                                                       (" AND %1='%2'").arg
                                                       (databaseTableColumn,
                                                        textFromLineEditEvolutionSujets));

                    string_chiffre_daffaire_semaine_query.append(QString
                                                                 (" AND %1='%2'").
                                                                 arg
                                                                 (databaseTableColumn,
                                                                  textFromLineEditEvolutionSujets));
                }
            }
        }

        //QDEBUG_STRING_OUTPUT_2("string_achats_semaine_query", string_achats_semaine_query);

        //QDEBUG_STRING_OUTPUT_2("string_chiffre_daffaire_semaine_query", string_chiffre_daffaire_semaine_query);

        qsql_query.clear();


        current_query_size =
                        YerithUtils::execQuery(qsql_query, string_achats_semaine_query);


        if (current_query_size > 0)
        {
            while (qsql_query.next())
            {
                current_day_purchases = qsql_query.value(0).toDouble();

                QString STRING_current_day_of_week =
                                YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT
                                (current_day_of_week);

                if (!YerithUtils::isEqualCaseInsensitive
                        (YerithUtils::EMPTY_STRING, STRING_current_day_of_week))
                {
                    a_temp_day_of_week_purchases =
                                    dayOfWeek__TO__purchases[current_day_of_week];

                    dayOfWeek__TO__purchases.insert(current_day_of_week,
                                                    current_day_purchases +
                                                    a_temp_day_of_week_purchases);
                }
            }
        }

        //              qDebug() << "++ string_chiffre_daffaire_semaine_query: " << string_chiffre_daffaire_semaine_query;

        qsql_query.clear();

        current_query_size =
                        YerithUtils::execQuery(qsql_query,
                                               string_chiffre_daffaire_semaine_query);

        if (current_query_size > 0)
        {
            while (qsql_query.next())
            {
                current_day_business_turnover =
                                qsql_query.value(0).toDouble();

                QString STRING_current_day_of_week =
                                YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT
                                (current_day_of_week);

                if (!YerithUtils::isEqualCaseInsensitive
                        (YerithUtils::EMPTY_STRING, STRING_current_day_of_week))
                {
                    a_temp_day_of_week_business_turnover =
                                    dayOfWeek__TO__businessturnover[current_day_of_week];

                    dayOfWeek__TO__businessturnover.insert(current_day_of_week,
                                                           current_day_business_turnover
                                                           +
                                                           a_temp_day_of_week_business_turnover);
                }
            }
        }

        current_day_date = current_day_date.addDays(1);

        ++i;
    }
    while (i < dates_range);

    //      qDebug() << dayOfWeek__TO__purchases;
    //      qDebug() << dayOfWeek__TO__businessturnover;

    _reportTexFileEndString.clear();


    if (YerithMainWindow::LANGUE_ANGLAISE)
    {
        _reportTexFileEndString
            .append(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                        (QObject::tr("Details in %1:")
                            .arg(YerithERPConfig::currency)));
    }
    else
    {
        _reportTexFileEndString
            .append(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                        (QObject::tr("Détails en %1:")
                            .arg(YerithERPConfig::currency)));
    }


    _reportTexFileEndString.prepend("\\textbf{").append("}\n");
    _reportTexFileEndString.append("\\begin{enumerate}[1.]\n");

    //Fill in the PDF file which amount of money for each day of week.

    double somme_totale_ventes_jour_semaine = 0.0;

    QMap<int, QString> ventes_achats_info;

    QMapIterator<int, double> it(dayOfWeek__TO__businessturnover);

    while (it.hasNext())
    {
        it.next();

        somme_totale_ventes_jour_semaine += it.value();

        if (YerithMainWindow::LANGUE_ANGLAISE)
        {
            ventes_achats_info.insert(it.key(),
                                      QString("\\item \\textbf{%1}: sales $\\rightarrow %2$, ")
                                        .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                                (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT(it.key())),
                                             YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                                (GET_CURRENCY_STRING_NUM(it.value()))));
        }
        else
        {
            ventes_achats_info.insert(it.key(),
                                      QString("\\item \\textbf{%1}: ventes $\\rightarrow %2$, ")
                                        .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                                (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT(it.key())),
                                             YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                                (GET_CURRENCY_STRING_NUM(it.value()))));
        }
    }
    for (uint j = 1; j <= 7; ++j)
    {
        if (!ventes_achats_info.contains(j))
        {
            //                      QDEBUG_STRING_OUTPUT_2_N("j - VENTES 0", j);
            if (YerithMainWindow::LANGUE_ANGLAISE)
            {
                ventes_achats_info.insert(j,
                                          QString("\\item \\textbf{%1}: sales $\\rightarrow %2$, ")
                                            .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                                    (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT(j)),
                                                 GET_CURRENCY_STRING_NUM(0.0)));
            }
            else
            {
                ventes_achats_info.insert(j,
                                          QString("\\item \\textbf{%1}: ventes $\\rightarrow %2$, ")
                                            .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                                    (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT(j)),
                                                 GET_CURRENCY_STRING_NUM(0.0)));
            }
        }
    }

    //      qDebug() << "VENTES ventes_achats_info: " << ventes_achats_info;

    //      QDEBUG_STRING_OUTPUT_2_N("somme_totale_ventes_jour_semaine", somme_totale_ventes_jour_semaine);

    double somme_totale_achats_jour_semaine = 0.0;

    QString current_complete_string_vente_info;

    QString current_prefix_string_vente_info;


    QMapIterator<int, double> it_achats(dayOfWeek__TO__purchases);

    QList<uint> achats_jours_semaines_presents;

    for (uint j = 1; j <= 7; ++j)
    {
        if (it_achats.hasNext())
        {
            it_achats.next();

            somme_totale_achats_jour_semaine += it_achats.value();

            current_prefix_string_vente_info =
                            ventes_achats_info.value(it_achats.key());
            if (!current_prefix_string_vente_info.isEmpty())
            {
                achats_jours_semaines_presents.append(it_achats.key());

                if (YerithMainWindow::LANGUE_ANGLAISE)
                {
                    current_complete_string_vente_info =
                        current_prefix_string_vente_info.append
                            (QString("purchases $\\rightarrow %1$\n")
                                .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                        (GET_CURRENCY_STRING_NUM(it_achats.value()))));
                }
                else
                {
                    current_complete_string_vente_info =
                        current_prefix_string_vente_info.append
                            (QString("achats $\\rightarrow %1$\n")
                                .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                        (GET_CURRENCY_STRING_NUM(it_achats.value()))));
                }

                ventes_achats_info.insert(it_achats.key(),
                                          current_complete_string_vente_info);
            }
        }
    }

    //              qDebug() << "VENTES - ACHATS COMPLETES I, ventes_achats_info: " << ventes_achats_info;

    for (uint j = 1; j <= 7; ++j)
    {
        if (!achats_jours_semaines_presents.contains(j))
        {
            //                      QDEBUG_STRING_OUTPUT_2_N("!achats_jours_semaines_presents.contains(j)", j);
            if (!ventes_achats_info.contains(j))
            {
                if (YerithMainWindow::LANGUE_ANGLAISE)
                {
                    current_complete_string_vente_info =
                        QString("\\item \\textbf{%1}: sales $\\rightarrow %2$, purchases $\\rightarrow %3$\n")
                            .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                    (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT(j)),
                                     GET_CURRENCY_STRING_NUM(0.0),
                                     GET_CURRENCY_STRING_NUM(0.0));
                }
                else
                {
                    current_complete_string_vente_info =
                        QString("\\item \\textbf{%1}: ventes $\\rightarrow %2$, purchases $\\rightarrow %3$\n")
                            .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                    (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT(j)),
                                     GET_CURRENCY_STRING_NUM(0.0),
                                     GET_CURRENCY_STRING_NUM(0.0));
                }
            }
            else
            {
                current_prefix_string_vente_info = ventes_achats_info.value(j);

                if (YerithMainWindow::LANGUE_ANGLAISE)
                {
                    current_complete_string_vente_info =
                        QString("%1 purchases $\\rightarrow %2$\n")
                            .arg(current_prefix_string_vente_info,
                                 GET_CURRENCY_STRING_NUM(0.0));
                }
                else
                {
                    current_complete_string_vente_info =
                        QString("%1 achats $\\rightarrow %2$\n")
                            .arg(current_prefix_string_vente_info,
                                 GET_CURRENCY_STRING_NUM(0.0));
                }
            }

            ventes_achats_info.insert(j, current_complete_string_vente_info);
        }
    }


    for (uint j = 1; j <= 7; ++j)
    {
        _reportTexFileEndString.append(ventes_achats_info.value(j));
    }


    //      qDebug() << "VENTES-ACHATS-COMPLETE ventes_achats_info: " << ventes_achats_info;

    _reportTexFileEndString.append("\\end{enumerate}\n");

    QMap<int, QString> barItems;

    double MAX_AMOUNT_ACHATS_VENTES = somme_totale_achats_jour_semaine +
                                      somme_totale_ventes_jour_semaine;

    double ratio_achats = 0.0;

    double ratio_ventes = 0.0;

    const int TICKS = 100;

    const double MAX_RATIO = 900.0;

    it.toFront();

    while (it.hasNext())
    {
        it.next();

        ratio_ventes = (it.value() * MAX_RATIO) / MAX_AMOUNT_ACHATS_VENTES;

        barItems.insert(it.key(),
                        QString("\\baritem{%1}{%2}{gray}\n")
                            .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                                    (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT(it.key())),
                                     QString::number(ratio_ventes, 'f', 2)));
    }

    for (uint k = 1; k <= 7; ++k)
    {
        if (!barItems.contains(k))
        {
            barItems.insert(k,
                            QString("\\baritem{%1}{0}{gray}\n").arg
                            (YerithUtils::LATEX_IN_OUT_handleForeignAccents
                             (YerithUtils::GET_DAYOFWEEK_FROM_QT_INT_CONSTANT
                              (k))));
        }
    }

    //              QDEBUG_QSTRINGLIST_OUTPUT("barItems - VENTES", barItems.values().join(" "));

    it_achats.toFront();

    QString sub_bar_achat;

    while (it_achats.hasNext())
    {
        it_achats.next();

        ratio_achats =
                        (it_achats.value() * MAX_RATIO) / MAX_AMOUNT_ACHATS_VENTES;

        sub_bar_achat =
                        QString(" \\subbaritem{}{%1}{purplish}\n").
                        arg(QString::number(ratio_achats, 'f', 2));

        if (barItems.contains(it_achats.key()))
        {
            barItems.insert(it_achats.key(),
                            QString("%1%2").arg(barItems.
                                                value(it_achats.key()),
                                                sub_bar_achat));
        }
    }

    for (uint k = 1; k <= 7; ++k)
    {
        if (!barItems.contains(k))
        {
            sub_bar_achat = QString(" \\subbaritem{}{0}{purplish}\n");

            barItems.insert(k, QString("%1%2").arg(barItems.value(k),
                                                   sub_bar_achat));
        }
    }

    //      qDebug() << "++ barItems: " << barItems.values().join(YerithUtils::EMPTY_STRING);

    QProcess aProcess;

    aProcess.setWorkingDirectory(YerithERPConfig::temporaryFilesDir);

    QString texDocument;
    texDocument.append(YerithUtils::_1a_tex);


    texDocument.replace("YERITHBARPERGROUP", "");

    texDocument.replace("YERITHBARITEMS",
                        barItems.values().join(YerithUtils::EMPTY_STRING));

    texDocument.replace("YERITHTICKS", QString::number(TICKS));


    if (YerithMainWindow::LANGUE_ANGLAISE)
    {
        texDocument.replace("YERITHLEGENDANALYSECOMPAREE",
                            "\\diagLegenditem{Ratio of days of week purchasing.}{purplish}");
        texDocument.replace("YERITHDIAGRAMMETITRE",
                            "Ratio of days of week income.");
        texDocument.replace("YERITHNIVEAUCHIFFREAFFAIRE", "Income Level");
    }
    else
    {
        texDocument.replace("YERITHLEGENDANALYSECOMPAREE",
                            "\\diagLegenditem{Ratio des achats jour--semaine.}{purplish}");
        texDocument.replace("YERITHDIAGRAMMETITRE",
                            "Ratio du chiffre d'affaire jour--semaine.");
        texDocument.replace("YERITHNIVEAUCHIFFREAFFAIRE",
                            "Niveau du chiffre d'affaire");
    }


    QString fileName1(YerithERPConfig::temporaryFilesDir + "/1a.tex");

    QFile tmpFile1(fileName1);

    if (tmpFile1.open(QFile::WriteOnly))
    {
        tmpFile1.write(texDocument.toUtf8());
    }
    tmpFile1.close();

    YerithInfoEntreprise &infoEntreprise = _allWindows->getInfoEntreprise();

    QString texDocument2;


    if (YerithMainWindow::LANGUE_ANGLAISE)
    {
        texDocument2.append(YerithUtils::EN_bar_diag_tex);
    }
    else
    {
        texDocument2.append(YerithUtils::FR_bar_diag_tex);
    }


    QString factureDate(YerithUtils::LATEX_IN_OUT_handleForeignAccents(infoEntreprise.getVille_LATEX()));

    YerithUtils::getCurrentLocaleDate(factureDate);

    QString longDateDebut;
    QString longDateFin;


    if (YerithMainWindow::LANGUE_ANGLAISE)
    {
        longDateDebut =
            QString("'%1'")
                .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                        (YerithUtils::englishLocale.toString(dateEdit_chiffre_daffaire_jour_semaine_debut->date())));

        longDateFin =
            QString("'%1'")
                .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                        (YerithUtils::englishLocale.toString(dateEdit_chiffre_daffaire_jour_semaine_fin->date())));
    }
    else
    {
        longDateDebut =
            QString("'%1'")
                .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                        (YerithUtils::frenchLocale.toString(dateEdit_chiffre_daffaire_jour_semaine_debut->date())));

        longDateFin =
            QString("'%1'")
                .arg(YerithUtils::LATEX_IN_OUT_handleForeignAccents
                        (YerithUtils::frenchLocale.toString(dateEdit_chiffre_daffaire_jour_semaine_fin->date())));
    }


    //qDebug() << "++ type fact. rapports - chiffe affaire: " << YerithConfig::typeOfFacturation;


    texDocument2.replace("YERITHPAPERSPEC", "a4paper");


    if (YerithUtils::isEqualCaseInsensitive(comboBoxEvolutionObjetsCurrentText,
                                            YerithTableauxDeBordWindow::OBJET_CAISSIERS)  ||
        YerithUtils::isEqualCaseInsensitive(comboBoxEvolutionObjetsCurrentText,
                                            YerithTableauxDeBordWindow::OBJET_CATEGORIES) ||
        YerithUtils::isEqualCaseInsensitive(comboBoxEvolutionObjetsCurrentText,
                                            YerithTableauxDeBordWindow::OBJET_CLIENTS))
    {
        if (textFromLineEditEvolutionSujets.isEmpty())
        {
            yerithFiltre.clear();
            yerithFiltre.append(QObject::tr("aucun filtre !"));
        }
    }
    else
    {
        yerithFiltre = YerithUtils::LATEX_IN_OUT_handleForeignAccents(yerithFiltre);
    }


    texDocument2.replace("YERITHMENTION", "");

    texDocument2.replace("YERITHFILTRE",
                         yerithFiltre.prepend("''").append("''"));

    texDocument2.replace("YERITHCHIFFREAFFAIREDATEDEBUT", longDateDebut);
    texDocument2.replace("YERITHCHIFFREAFFAIREDATEFIN", longDateFin);
    texDocument2.replace("YERITHCHARTFIN", _reportTexFileEndString);
    texDocument2.replace("YERITHENTREPRISE",
                         infoEntreprise.getNomCommercial_LATEX());

    texDocument2.replace("YERITHACTIVITESENTREPRISE",
                         infoEntreprise.getSecteursActivitesTex());

    texDocument2.replace("YERITHBOITEPOSTALE",
                         infoEntreprise.getBoitePostal());

    texDocument2.replace("YERITHVILLE", infoEntreprise.getVille_LATEX());
    texDocument2.replace("YERITHPAYS", infoEntreprise.getPaysTex());
    texDocument2.replace("YERITHEMAIL", infoEntreprise.getEmail_LATEX());
    texDocument2.replace("YERITHTELEPHONE", infoEntreprise.getTelephone());
    texDocument2.replace("YERITHDATE", factureDate);

    texDocument2.replace("YERITHNOMUTILISATEUR",
                         QString("%1 %2")
                            .arg(YerithUtils::getAllWindows()->getUser()->titreTex(),
                                 YerithUtils::getAllWindows()->getUser()->nom_completTex()));

    texDocument2.replace("YERITHSUCCURSALE",
                         YerithUtils::LATEX_IN_OUT_handleForeignAccents
						 	 (YerithERPConfig::THIS_SITE_LOCALISATION_NAME));

    texDocument2.replace("YERITHHEUREDIMPRESSION", CURRENT_TIME);
    texDocument2.replace("YERITHCOMPTEBANCAIRENR",
                         infoEntreprise.getNumeroCompteBancaire());
    texDocument2.replace("YERITHCONTRIBUABLENR",
                         infoEntreprise.getNumeroDeContribuable());
    texDocument2.replace("YERITHAGENCECOMPTEBANCAIRE",
                         infoEntreprise.getAgenceCompteBancaireTex());

    texDocument2.replace("1a.tex", fileName1);


    if (YerithMainWindow::LANGUE_ANGLAISE)
    {
        texDocument2.replace("YERITHTITREDOCUMENT",
                             QString("Chart illustrating days of week income from %1 to %2.")
                                .arg(longDateDebut,
                                     longDateFin));
    }
    else
    {
        texDocument2.replace("YERITHTITREDOCUMENT",
                             QString("Diagramme r\\'epr\\'esentatif des chiffres"
                                     " d'affaire par jour de la semaine du %1 au %2.")
                                .arg(longDateDebut,
                                     longDateFin));
    }


    //qDebug() << "++ test: " << texDocument2;

    YerithUtils::LATEX_IN_OUT_handleForeignAccents(texDocument2);

    QString fileName(FILE_NAME_USERID_CURRENT_TIME("evolution-chiffre-affaire-jour-semaine"));

    fileName.append(".");

    QString tmpFilePrefix(YerithERPConfig::temporaryFilesDir + "/" + fileName);

    QFile tmpFile(tmpFilePrefix + "tex");

    if (tmpFile.open(QFile::WriteOnly))
    {
        tmpFile.write(texDocument2.toUtf8());
    }

    tmpFile.close();

    //qDebug() << "++ tmpFile: " << tmpFile.fileName();

    QStringList progArguments;
    QString texRm(tmpFile.fileName().remove(".tex"));
    progArguments << texRm;

    //          qDebug() << "++ file name to latex compile bar diag: " << texRm;

    aProcess.start(YerithERPConfig::pathToLatex(), progArguments);
    aProcess.waitForFinished(-1);

    progArguments.clear();
    progArguments << QString("%1.dvi").arg(texRm);

    aProcess.start(YerithERPConfig::pathToDvips(), progArguments);
    aProcess.waitForFinished(-1);

    progArguments.clear();
    progArguments << QString("-dALLOWPSTRANSPARENCY");
    progArguments << QString("%1.ps").arg(texRm);
    progArguments << QString("%1.pdf").arg(texRm);

    aProcess.start(YerithERPConfig::pathToPs2Pdf(), progArguments);
    aProcess.waitForFinished(-1);

    progArguments.clear();
    progArguments << tmpFilePrefix + "pdf";

    //          qDebug() << "++ test it: " << tmpFilePrefix + "pdf";

    aProcess.startDetached(YerithERPConfig::pathToPdfReader, progArguments);

    //qDebug() << "\texit status evince: " << _aProcess->exitStatus();
}
