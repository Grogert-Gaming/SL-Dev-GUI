#ifndef MANAGER_FRAME_H
#define MANAGER_FRAME_H

#include "macros.h"
#include "SystemManager.h"
#include <wx/wx.h>
#include <wx/listbox.h>
#include <wx/editlbox.h>
#include <wx/listctrl.h>
#include <wx/stattext.h>
#include <wx/dirdlg.h>
#include <wx/filedlg.h>
#include <unordered_map>
#include <filesystem>
#include <fstream>

struct ListData {
	wxString directory;
	wxString lastBuilt = STATUS_BUILD_NEVER;
};

class ManagerFrame : public wxFrame {
public:
	ManagerFrame();

	~ManagerFrame();
private:
	// Dynamic Elements
	wxEditableListBox* elbProjects;
	wxTextCtrl* txtServerDir;
	wxTextCtrl* txtServerExePath;
	wxTextCtrl* txtPluginsDir;
	wxTextCtrl* txtProjDir;
	wxStaticText* lblCurProject;
	wxStaticText* lblServerStatus;
	wxStaticText* lblBuildStatus;

	// Button controls
	wxButton* btnBuildDLL;
	wxButton* btnUpdateDLL;
	wxButton* btnPluginsDirOpen;
	wxButton* btnServerDirOpen; 
	wxButton* btnServerStart;
	wxButton* btnServerStop;
	wxButton* btnServerRestart;

	// Element string values
	wxString selectedPlugin;
	wxString serverDir;
	wxString serverExePath;
	wxString pluginsDir;
	wxString projDir;

	// Plugin map
	std::unordered_map<wxString, ListData> plugins;

	// Server operations
	SystemManager* sysMan;

	// Event Handlers
	void OnPluginAdded(wxListEvent& ev);
	void OnPluginRemoved(wxListEvent& ev);
	void OnPluginSelected(wxListEvent& ev);
	void OnPluginRenamed(wxListEvent& ev);

	void OnSetServerDir(wxCommandEvent& ev);
	void OnSetPluginsDir(wxCommandEvent& ev);
	void OnSetProjDir(wxCommandEvent& ev);
	void OnSetServerExePath(wxCommandEvent& ev);

	void OnOpenServerDir(wxCommandEvent& ev);
	void OnOpenPluginsDir(wxCommandEvent& ev);
	void OnOpenProjDir(wxCommandEvent& ev);
	
	void OnStartServer(wxCommandEvent& ev);
	void OnStopServer(wxCommandEvent& ev);
	void OnRestartServer(wxCommandEvent& ev);
	void OnOpenProject(wxCommandEvent& ev);
	void OnBuildDLL(wxCommandEvent& ev);
	void OnUpdateDLL(wxCommandEvent& ev);

	// Modify the state of the GUI elements
	void LoadConfig();
	void SaveConfig();

	// Extras
	void ToggleServerControls(wxCommandEvent* sender, bool senderState = true);
	wxStandardID GetDir(std::string title, wxString& dir, wxTextCtrl*& ctrl);
	wxStandardID GetFile(std::string title, wxString& dir, wxTextCtrl*& ctrl);
	wxString GetListItem(size_t index);
	wxString GetLastListItem();
	wxBoxSizer* MakeBrowseControl(wxPanel*& panel, wxTextCtrl*& textbox, void (ManagerFrame::* method)(wxCommandEvent&), std::string label, std::string placeholder);
};

#endif // MANAGER_FRAME_H