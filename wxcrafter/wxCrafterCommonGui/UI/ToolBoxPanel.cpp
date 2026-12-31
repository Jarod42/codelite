#include "ToolBoxPanel.h"

#include "UI/wxguicraft_main_view.h"
#include "allocator_mgr.h"
#include "aui/clAuiBook.hpp"
#include "cl_command_event.h"
#include "codelite_events.h"
#include "event_notifier.h"
#include "wxgui_bitmaploader.h"

#include <vector>
#include <wx/bmpbuttn.h>
#include <wx/intl.h>

ToolBoxPanel::ToolBoxPanel(wxWindow* parent, GUICraftMainPanel* mainView)
    : ToolBoxPanelBase(parent)
    , m_mainView(mainView)
{
    clAuiBook::ApplyTabArtSimple(m_auiBook);

    const wxCrafter::ResourceLoader bitmaps;

    m_auiBook->SetPageBitmap(0, bitmaps.Bundle("wxdialog")); // Forms
    m_auiBook->SetPageBitmap(1, bitmaps.Bundle("wxflexgridsizer")); // Sizers
    m_auiBook->SetPageBitmap(2, bitmaps.Bundle("")); // Containers
    m_auiBook->SetPageBitmap(3, bitmaps.Bundle("wxbutton")); // Controls
    m_auiBook->SetPageBitmap(4, bitmaps.Bundle("")); // Menu / ToolBar
    m_auiBook->SetPageBitmap(5, bitmaps.Bundle("")); // wxRibbonBar
    m_auiBook->SetPageBitmap(6, bitmaps.Bundle("")); // Advanced

    const auto initButton = [&bitmaps](wxBitmapButton* button, const char* bitmap, int id) {
        button->SetBitmap(bitmaps.Bundle(bitmap));
        button->SetId(id);
    };

    initButton(m_bmpButton_wxDialog, "wxdialog", ID_WXDIALOG);
    initButton(m_bmpButton_wxFrame, "wxframe", ID_WXFRAME);
    initButton(m_bmpButton_wxPanel_top_level, "wxpanel", ID_WXPANEL_TOPLEVEL);
    initButton(m_bmpButton_wxWizard, "wxwizard", ID_WXWIZARD);
    initButton(m_bmpButton_wxImageList, "wximglist", ID_WXIMAGELIST);
    initButton(m_bmpButton_wxPopupWindow, "wxpopupwindow", ID_WXPOPUPWINDOW);
    initButton(m_bmpButton_wxPopupTransientWindow, "wxpopuptransientwindow", ID_WXPOPUPTRANSIENTWINDOW);
    initButton(m_bmpButton_wxBitmap, "wxbitmap", ID_WXBITMAP);

    initButton(m_bmpButton_wxBoxSizer, "wxboxsizer_v", ID_WXBOXSIZER);
    initButton(m_bmpButton_wxFlexGridSizer, "wxflexgridsizer", ID_WXFLEXGRIDSIZER);
    initButton(m_bmpButton_wxStaticBoxSizer, "wxstaticboxsizer", ID_WXSTATICBOXSIZER);
    initButton(m_bmpButton_wxGridSizer, "wxgridsizer", ID_WXGRIDSIZER);
    initButton(m_bmpButton_wxGridBagSizer, "wxgridbagsizer", ID_WXGRIDBAGSIZER);
    initButton(m_bmpButton_wxWrapSizer, "wxwrapsizer", ID_WXWRAPSIZER);
    initButton(m_bmpButton_wxStdDialogButtonSizer, "stddlgbuttonsizer", ID_WXSTDDLGBUTTONSIZER);
    initButton(m_bmpButton_std_button, "wxbutton", ID_WXSTDBUTTON);
    initButton(m_bmpButton_spacer, "spacer", ID_WXSPACER);
    initButton(m_bmpButton_wxAuiManager, "wxauimgr", ID_WXAUIMANAGER);

    initButton(m_bmpButton_wxPanel, "wxpanel", ID_WXPANEL);
    initButton(m_bmpButton_wxScrolledWindow, "wxscrolledwindow", ID_WXSCROLLEDWIN);
    initButton(m_bmpButton_wxSplitterWindow, "wxsplitterwindow", ID_WXSPLITTERWINDOW);
    initButton(m_bmpButton_wxSplitterWindowPage, "wxpanel", ID_WXSPLITTERWINDOW_PAGE);
    initButton(m_bmpButton_NotebookPage, "notebook-page", ID_WXPANEL_NOTEBOOK_PAGE);
    initButton(m_bmpButton_wxWizardPage, "wxwizardpage", ID_WXWIZARDPAGE);
    initButton(m_bmpButton_wxNotebook, "wxnotebook", ID_WXNOTEBOOK);
    initButton(m_bmpButton_wxListbook, "wxlistbook", ID_WXLISTBOOK);
    initButton(m_bmpButton_wxChoicebook, "wxchoicebook", ID_WXCHOICEBOOK);
    initButton(m_bmpButton_wxTreebook, "wxtreebook", ID_WXTREEBOOK);
    initButton(m_bmpButton_wxToolbook, "wxtoolbook", ID_WXTOOLBOOK);
    initButton(m_bmpButton_wxAuiNotebook, "wxauinotebook", ID_WXAUINOTEBOOK);
    initButton(m_bmpButton_wxSimplebook, "wxsimplebook", ID_WXSIMPLEBOOK);
    initButton(m_bmpButton_wxCollapsiblePane, "wxcollapsiblepane", ID_WXCOLLAPSIBLEPANE);
    initButton(m_bmpButton_wxCollapsiblePanePane, "wxpanel", ID_WXCOLLAPSIBLEPANE_PANE);
    initButton(m_bmpButton_wxGLCanvas, "wxglcanvas", ID_WXGLCANVAS);

    initButton(m_bmpButton_wxButton, "wxbutton", ID_WXBUTTON);
    initButton(m_bmpButton_wxBitmapButton, "wxbitmapbutton", ID_WXBITMAPBUTTON);
    initButton(m_bmpButton_wxHyperlinkCtrl, "wxhyperlink", ID_WXHYPERLINK);
    initButton(m_bmpButton_wxToggleButton, "wxtogglebutton", ID_WXTOGGLEBUTTON);
    initButton(m_bmpButton_wxSpinButton, "wxspinbutton", ID_WXSPINBUTTON);
    initButton(m_bmpButton_wxSpinCtrl, "wxspinctrl", ID_WXSPINCTRL);
    initButton(m_bmpButton_wxSpinCtrlDouble, "wxspinctrldouble", ID_WXSPINCTRLDOUBLE);
    initButton(m_bmpButton_wxBitmapToggleButton, "wxbitmaptogglebutton", ID_WXBITMAPTOGGLEBUTTON);
    initButton(m_bmpButton_wxCheckBox, "wxcheckbox", ID_WXCHECKBOX);
    initButton(m_bmpButton_wxRadioBox, "wxradiobox", ID_WXRADIOBOX);
    initButton(m_bmpButton_wxRadioButton, "wxradiobutton", ID_WXRADIOBUTTON);
    initButton(m_bmpButton_wxStaticText, "wxstatictext", ID_WXSTATICTEXT);
    initButton(m_bmpButton_wxStaticLine, "wxstaticline", ID_WXSTATICLINE);
    initButton(m_bmpButton_wxTextCtrl, "wxtextctrl", ID_WXTEXTCTRL);
    initButton(m_bmpButton_wxRichTextCtrl, "wxrichtextctrl", ID_WXRICHTEXT);
    initButton(m_bmpButton_wxStaticBitmap, "wxbitmap", ID_WXSTATICBITMAP);
    initButton(m_bmpButton_wxHtmlWindow, "wxhtmlwindow", ID_WXHTMLWIN);
    initButton(m_bmpButton_wxStyledTextCtrl, "stc", ID_WXSTC);
    initButton(m_bmpButton_wxChoice, "wxchoice", ID_WXCHOICE);
    initButton(m_bmpButton_wxComboBox, "wxcombobox", ID_WXCOMBOBOX);
    initButton(m_bmpButton_wxBitmapComboBox, "wxbitmapcombobox", ID_WXBITMAPCOMBOBOX);
    initButton(m_bmpButton_wxListBox, "wxlistbox", ID_WXLISTBOX);
    initButton(m_bmpButton_wxSimpleHtmlListBox, "wxhtmllistbox", ID_WXSIMPLEHTMLLISTBOX);
    initButton(m_bmpButton_wxHtmlListBox, "wxhtmllistbox", ID_WXHTMLLISTBOX);
    initButton(m_bmpButton_wxVListBox, "wxvlistbox", ID_WXVLISTBOX);
    initButton(m_bmpButton_wxEditableListBox, "wxeditablelistbox", ID_WXEDITABLELISTBOX);
    initButton(m_bmpButton_wxCheckListBox, "wxchecklistbox", ID_WXCHECKLISTBOX);
    initButton(m_bmpButton_wxRearrangeList, "wxrearrangelist", ID_WXREARRANGELIST);
    initButton(m_bmpButton_wxListCtrl, "wxlistctrl", ID_WXLISTCTRL);
    initButton(m_bmpButton_wxGrid, "wxgrid", ID_WXGRID);
    initButton(m_bmpButton_wxTreeCtrl, "wxtreectrl", ID_WXTREECTRL);
    initButton(m_bmpButton_wxActivityIndicator, "wxactivityindicator", ID_WXACTIVITYINDICATOR);
    initButton(m_bmpButton_wxSlider, "wxslider", ID_WXSLIDER);
    initButton(m_bmpButton_wxGauge, "wxgauge", ID_WXGAUGE);
    initButton(m_bmpButton_wxScrollBar, "wxscrollbar", ID_WXSCROLLBAR);
    initButton(m_bmpButton_wxSearchCtrl, "wxsearchctrl", ID_WXSEARCHCTRL);
    initButton(m_bmpButton_wxColourPickerCtrl, "wxcolourpicker", ID_WXCOLORPICKER);
    initButton(m_bmpButton_wxFontPickerCtrl, "wxfontpickerctrl", ID_WXFONTPICKER);
    initButton(m_bmpButton_wxFilePickerCtrl, "wxfilepickerctrl", ID_WXFILEPICKER);
    initButton(m_bmpButton_wxDirPickerCtrl, "wxdirpickerctrl", ID_WXDIRPICKER);
    initButton(m_bmpButton_wxDatePickerCtrl, "wxdatepickerctrl", ID_WXDATEPICKER);
    initButton(m_bmpButton_wxTimePickerCtrl, "wxtimepickerctrl", ID_WXTIMEPICKERCTRL);
    initButton(m_bmpButton_wxCalendarCtrl, "wxcalendarctrl", ID_WXCALEDARCTRL);
    initButton(m_bmpButton_wxGenericDirCtrl, "wxgenericdirctrl", ID_WXGENERICDIRCTRL);
    initButton(m_bmpButton_CustomControl, "custom", ID_WXCUSTOMCONTROL);

    initButton(m_bmpButton_wxMenuBar, "wxmenubar", ID_WXMENUBAR);
    initButton(m_bmpButton_wxMenu, "wxmenu", ID_WXMENU);
    initButton(m_bmpButton_SubMenu, "wxsubmenu", ID_WXSUBMENU);
    initButton(m_bmpButton_wxMenuItem, "wxmenuitem", ID_WXMENUITEM);
    initButton(m_bmpButton_wxToolBar, "wxtoolbar", ID_WXTOOLBAR);
    initButton(m_bmpButton_wxAuiToolBar, "wxauitoolbar", ID_WXAUITOOLBAR);
    initButton(m_bmpButton_ToolbarItem, "wxmenuitem", ID_WXTOOLBARITEM);
    initButton(m_bmpButton_ToolbarSeparator, "wxstaticline_v", ID_WXTOOLBARITEM_SEPARATOR);
    initButton(m_bmpButton_wxStatusBar, "wxstatusbar", ID_WXSTATUSBAR);

    initButton(m_bmpButton_wxRibbonBar, "wxribbonbar", ID_WXRIBBONBAR);
    initButton(m_bmpButton_wxRibbonPage, "wxribbonpage", ID_WXRIBBONPAGE);
    initButton(m_bmpButton_wxRibbonPanel, "wxribbonpanel", ID_WXRIBBONPANEL);
    initButton(m_bmpButton_wxRibbonButtonBar, "wxribbonbuttonbar", ID_WXRIBBONBUTTONBAR);
    initButton(m_bmpButton_wxRibbonButtonNormal, "wxribbonbutton", ID_WXRIBBONBUTTON);
    initButton(m_bmpButton_wxRibbonButtonDropdown, "wxribbonbutton_dropdown", ID_WXRIBBONDROPDOWNBUTTON);
    initButton(m_bmpButton_wxRibbonButtonHybrid, "wxribbonbutton_hybrid", ID_WXRIBBONHYBRIDBUTTON);
    initButton(m_bmpButton_wxRibbonButtonToggle, "wxribbonbutton_toggle", ID_WXRIBBONTOGGLEBUTTON);
    initButton(m_bmpButton_wxRibbonToolBar, "wxtoolbar", ID_WXRIBBONTOOLBAR);
    initButton(m_bmpButton_wxRibbonToolNormal, "wxribbontool", ID_WXRIBBONTOOL);
    initButton(m_bmpButton_wxRibbonToolDropdown, "wxribbontool_dropdown", ID_WXRIBBONDROPDOWNTOOL);
    initButton(m_bmpButton_wxRibbonToolHybrid, "wxribbontool_hybrid", ID_WXRIBBONHYBRIDTOOL);
    initButton(m_bmpButton_wxRibbonToolToggle, "wxribbontool_toggle", ID_WXRIBBONTOGGLETOOL);
    initButton(m_bmpButton_wxRibbonToolSeparator, "wxstaticline", ID_WXRIBBONTOOLSEPARATOR);
    initButton(m_bmpButton_wxRibbonGallery, "wxribbongallery", ID_WXRIBBONGALLERY);
    initButton(m_bmpButton_wxRibbonGalleryItem, "wxribbongalleryitem", ID_WXRIBBONGALLERYITME);

    initButton(m_bmpButton_wxDataViewListCtrl, "wxdataviewlistctrl", ID_WXDATAVIEWLISTCTRL);
    initButton(m_bmpButton_wxDataViewTreeCtrl, "wxdataviewtreectrl", ID_WXDATAVIEWTREECTRL);
    initButton(m_bmpButton_wxDataViewTreeListCtrl, "wxdataviewctrl", ID_WXDATAVIEWTREELISTCTRL);
    initButton(m_bmpButton_column, "wxcolumn", ID_WXDATAVIEWCOL);
    initButton(m_bmpButton_wxPropertyGridManager, "wxpropertygridmanager", ID_WXPROPERTYGRIDMANAGER);
    initButton(m_bmpButton_wxTreeListCtrl, "wxtreelistctrl", ID_WXTREELISTCTRL);
    initButton(m_bmpButton_wxPGProperty, "wxpgproperty", ID_WXPGPROPERTY);
    initButton(m_bmpButton_wxBannerWindow, "wxbannerwindow", ID_WXBANNERWINDOW);
    initButton(m_bmpButton_wxCommandLinkButton, "wxcommandlinkbutton", ID_WXCOMMANDLINKBUTTON);
    initButton(m_bmpButton_wxTimer, "wxtimer", ID_WXTIMER);
    initButton(m_bmpButton_wxTaskBarIcon, "wxtaskbaricon", ID_WXTASKBARICON);
    initButton(m_bmpButton_wxInfoBar, "wxinfobar", ID_WXINFOBAR);
    initButton(m_bmpButton_wxInfoBarButton, "wxbutton", ID_WXINFOBARBUTTON);
    initButton(m_bmpButton_wxWebView, "wxwebview", ID_WXWEBVIEW);
    initButton(m_bmpButton_wxAnimationCtrl, "wxanimationctrl", ID_WXANIMATIONCTRL);
    initButton(m_bmpButton_wxMediaCtrl, "wxmediactrl-16", ID_WXMEDIACTRL);

    GetSizer()->Fit(this);
    EventNotifier::Get()->Bind(wxEVT_CMD_COLOURS_FONTS_UPDATED, &ToolBoxPanel::OnEditorColoursUpdated, this);
}

ToolBoxPanel::~ToolBoxPanel()
{
    EventNotifier::Get()->Unbind(wxEVT_CMD_COLOURS_FONTS_UPDATED, &ToolBoxPanel::OnEditorColoursUpdated, this);
}

void ToolBoxPanel::OnEditorColoursUpdated(clCommandEvent& event)
{
    event.Skip();
    clAuiBook::ApplyTabArtSimple(m_auiBook);
    m_auiBook->Refresh();
}

void ToolBoxPanel::OnControlUI(wxUpdateUIEvent& event)
{
    GUICraftItemData* data = m_mainView->GetSelItemData();

    if (data && data->m_wxcWidget) {
        wxcWidget* widget = data->m_wxcWidget;

        if (widget->GetType() == ID_WXSCROLLEDWIN && event.GetId() == ID_WXAUIMANAGER &&
            Allocator::Instance()->GetInsertionType(event.GetId(), data->m_wxcWidget->GetType(), false) ==
                Allocator::INSERT_CHILD) {
            event.Enable(false);

        } else if (widget->IsTopWindow() && widget->HasMenuBar() && event.GetId() == ID_WXMENUBAR) {
            event.Enable(false);

        } else if (widget->IsTopWindow() && widget->HasToolBar() && event.GetId() == ID_WXTOOLBAR) {
            event.Enable(false);

        } else if (widget->IsTopWindow() && widget->HasStatusBar() && event.GetId() == ID_WXSTATUSBAR) {
            event.Enable(false);

        } else if (Allocator::Instance()->GetInsertionType(
                       event.GetId(), data->m_wxcWidget->GetType(), false, widget) != Allocator::INSERT_NONE) {
            event.Enable(true);

        } else {
            event.Enable(false);
        }

    } else if (!data) {
        // Root item is selected
        int type = wxcWidget::GetWidgetType(event.GetId());
        event.Enable(type == TYPE_FORM || type == TYPE_WIZARD || type == TYPE_FORM_FRAME || type == TYPE_IMGLIST);

    } else {
        event.Enable(false);
    }
}
