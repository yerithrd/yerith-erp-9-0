/*
 * yerith-erp-pointdevente-liststocks-window.cpp
 *
 *      Author: Pr. Prof. Dr.-Ing. Xavier Noundou
 */

#include "yerith-erp-pointdevente-liststocks-window.hpp"


#include "src/utils/yerith-erp-sqltable-model.hpp"

#include "src/utils/yerith-erp-config.hpp"

#include "src/users/yerith-erp-users.hpp"


#include <QtWidgets/QDesktopWidget>


YerithPointDeVenteListStocksWindow::YerithPointDeVenteListStocksWindow()
:YerithWindowsCommons(),
 _logger(new YerithLogger("YerithVenteListStocksWindow"))
{
    _windowName = QString("%1 - %2")
                	.arg(GET_YERITH_ERP_WINDOW_TITLE_MACRO,
                		 QObject::tr("stocks à vendre"));

    _windowName_WITH_NO_MAINTENANCE = _windowName;

    setupUi(this);

    mySetupUi(this);


    QMESSAGE_BOX_STYLE_SHEET =
                    QString("QMessageBox {background-color: rgb(%1);}"
                            "QMessageBox QLabel {color: rgb(%2);}").arg
                    (COLOUR_RGB_STRING_YERITH_ORANGE_243_162_0,
                     COLOUR_RGB_STRING_YERITH_GREEN_0_255_0);


    setYerithTableView_FROM_WINDOWS_COMMONS(tableView_PDV_list_stocks);


    MACRO_TO_DEFINE_CURRENT_VIEW_WINDOW_FOR_TABLE_PAGINATION(tableView_PDV_list_stocks);


    _list_actions_to_enable_on_positive_tableview_ROW_COUNT
		<< actionAUGMENTER_LA_POLICE_DU_TABLEAU
		<< actiondiminuer_la_police_du_tableau
		<< actionExporter_au_format_csv;



    _NOT_VISIBLE_FOR_USER_DB_TABLE_COLUMN_NAME
            << YerithDatabaseTableColumn::REFERENCE
            << YerithDatabaseTableColumn::DESCRIPTION_PRODUIT
            << YerithDatabaseTableColumn::PRIX_UNITAIRE
            << YerithDatabaseTableColumn::PRIX_UNITAIRE_EN_GROS
            << YerithDatabaseTableColumn::MONTANT_TVA
            << YerithDatabaseTableColumn::MONTANT_TVA_EN_GROS
            << YerithDatabaseTableColumn::PRIX_VENTE_EN_GROS
            << YerithDatabaseTableColumn::STOCK_DALERTE
            << YerithDatabaseTableColumn::IMAGE_PRODUIT
            << YerithDatabaseTableColumn::DATE_ENTREE
            << YerithDatabaseTableColumn::LOCALISATION
            << YerithDatabaseTableColumn::NOM_ENTREPRISE_FOURNISSEUR
            << YerithDatabaseTableColumn::LOTS_ENTRANT
            << YerithDatabaseTableColumn::QUANTITE_PAR_LOT
            << YerithDatabaseTableColumn::HISTORIQUE_STOCK_ACTIF
            << YerithDatabaseTableColumn::HISTORIQUE_STOCK
            << YerithDatabaseTableColumn::PRIX_DACHAT
            << YerithDatabaseTableColumn::REFERENCE_RECU_DACHAT
            << YerithDatabaseTableColumn::ENREGISTREUR_STOCK
            << YerithDatabaseTableColumn::NOM_ENTREPRISE_CLIENT
            << YerithDatabaseTableColumn::IS_SERVICE
            << YerithDatabaseTableColumn::UNITE_DE_MESURE
            << YerithDatabaseTableColumn::UNITE_DE_MESURE_DE_VENTE;


    setup_select_configure_dbcolumn(YerithDatabase::STOCKS);


    reinitialiser_colones_db_visibles();


    connect(actionExporter_au_format_csv,
            SIGNAL(triggered()),
            this,
            SLOT(export_csv_file()));

    connect(actionAUGMENTER_LA_POLICE_DU_TABLEAU,
    		SIGNAL(triggered()),
    		this,
            SLOT(incrementFontSize__OF_TABLE()));

    connect(actiondiminuer_la_police_du_tableau,
    		SIGNAL(triggered()),
    		this,
            SLOT(decrementFontSize__OF_TABLE()));


    enableResizing();
}


void YerithPointDeVenteListStocksWindow::listStocks(YerithSqlTableModel &aSqlTableModel)
{
	retranslateUi(this);

	tableView_PDV_list_stocks->_currentViewWindow = this;

    tableView_PDV_list_stocks->lister_les_elements_du_tableau(aSqlTableModel,
                                                              YerithERPConfig::salesStrategy,
															  YerithUtils::EMPTY_STRING,
															  false);

    if (YerithUtils::isEqualCaseInsensitive(YerithERPConfig::STRATEGIE_VENTE_SORTIE_FEFO,
             	 	 	 	 	 	 	 	YerithERPConfig::salesStrategy)					||
        YerithUtils::isEqualCaseInsensitive(YerithERPConfig::STRATEGIE_VENTE_SORTIE_FIFO,
                                            YerithERPConfig::salesStrategy)			        ||
		YerithUtils::isEqualCaseInsensitive(YerithERPConfig::STRATEGIE_VENTE_SORTIE_LIFO,
                                            YerithERPConfig::salesStrategy))
    {
        tableView_PDV_list_stocks->setSortingEnabled(false);
    }
    else				//YerithConfig::STRATEGIE_VENTE_SORTIE_ALL
    {
        tableView_PDV_list_stocks->setSortingEnabled(true);
    }

    yerith_hide_columns();

    tableView_PDV_list_stocks->selectRow(0);

    char *aWindowTitleWithStrategy = const_cast<char *>
    			(YerithUtils::getWindowTitleWithStrategy(this).toStdString().c_str());

    YERITH_set_windowName_TRANSLATED(YerithMainWindow::get_TRANSLATED_WindowName(aWindowTitleWithStrategy),
      								 _curStocksTableModel);
    show();
}


bool YerithPointDeVenteListStocksWindow::export_csv_file()
{
    bool success = false;

    QList<int> tableColumnsToIgnore;

    fill_table_columns_to_ignore(tableColumnsToIgnore);

    if (YerithMainWindow::LANGUE_ANGLAISE)
    {
        success = YerithUtils::export_csv_file(*this,
                                               *tableView_PDV_list_stocks,
                                               tableColumnsToIgnore,
                                               "yerith-erp-pdv-listing-stocks-csv-format",
                                               "stock listing");
    }
    else
    {
        success = YerithUtils::export_csv_file(*this,
                                               *tableView_PDV_list_stocks,
                                               tableColumnsToIgnore,
                                               "yerith-erp-pdv-listing-stocks-csv-format",
                                               "fiche des stocks");
    }


    return success;
}


void YerithPointDeVenteListStocksWindow::reinitialiser_colones_db_visibles()
{
    _visibleDBColumnNameStrList.clear();

    _visibleDBColumnNameStrList
            << YerithDatabaseTableColumn::ID
            << YerithDatabaseTableColumn::DESIGNATION
            << YerithDatabaseTableColumn::NOM_DEPARTEMENT_PRODUIT
            << YerithDatabaseTableColumn::CATEGORIE
            << YerithDatabaseTableColumn::PRIX_VENTE
            << YerithDatabaseTableColumn::QUANTITE_TOTALE
            << YerithDatabaseTableColumn::LOCALISATION_STOCK
            << YerithDatabaseTableColumn::DATE_PEREMPTION;
}


