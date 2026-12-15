/*
 * yerith-erp-pointdevente-liststocks-window.hpp
 *
 *      Author: Pr. Prof. Dr.-Ing. Xavier Noundou
 */

#ifndef SRC_YERITH_VENTE_LISTSTOCKS_WINDOW_HPP_
#define SRC_YERITH_VENTE_LISTSTOCKS_WINDOW_HPP_

#include "../../../ui_yerith-erp-pointdevente-liststocks-window.h"


#include "src/yerith-erp-windows.hpp"

#include "src/windows/yerith-erp-window-commons.hpp"


class YerithERPWindows;
class YerithSqlTableModel;
class YerithPOSUser;


class YerithPointDeVenteListStocksWindow : public YerithWindowsCommons,
    									   private Ui_YerithVenteListStocksWindow
{
	Q_OBJECT

public:

    YERITH_CLASS_OPERATORS

	YerithPointDeVenteListStocksWindow();

    inline ~YerithPointDeVenteListStocksWindow()
    {
        delete _logger;
    }

    virtual inline QToolBar *getQMainWindowToolBar()
    {
        return toolBar_POS_Ventes_List_Stocks;
    }

    void listStocks(YerithSqlTableModel &aSqlTableModel);


public slots:

    bool export_csv_file();


protected:

    virtual void reinitialiser_colones_db_visibles();

    inline void virtual resizeEvent(QResizeEvent *event)
    {
        tableView_PDV_list_stocks->resize(event->size());
    }


private:

    YerithLogger *_logger;
};

#endif /* SRC_YERITH_VENTE_LISTSTOCKS_WINDOW_HPP_ */
