// Earth & Beyond client (reconstruction): app\client\unknown_7e1e40.cpp. PROVISIONAL file name (D137).
#include "unknown_7e1e40.h"

// client .data 0xBA101C..0xBA102C: no reader found
static int Unknown_BA101C[5] = { 0, (int)0x80000000, (int)0x80000000, 0, 0 };	// NAME 1: neutral (D10), unread

Sub14CUnknown18Class::Sub14CUnknown18Class()
	: DownloadStream(NULL), MemoryStream(NULL), Moniker(NULL), Unknown24(NULL), Binding(NULL), PostData(NULL),
	  Unknown30(0), Unknown34(false), Unknown35(false), Unknown38(0), Unknown3C(0), Callback(NULL)
{
}

STDMETHODIMP_(ULONG) Sub14CUnknown18Class::AddRef()
{
	return Unknown14++;
}

STDMETHODIMP_(ULONG) Sub14CUnknown18Class::Release()
{
	if (--Unknown14 == 0) {
		delete this;
		return 0;
	}
	return Unknown14;
}

// 0x7E1F10: the member-unwind EH frame (states 1, 0) comes from operator delete without <new>'s throw(): this
// object does not include <vector> (registration_callback.h)
Sub14CUnknown18Class::~Sub14CUnknown18Class()
{
}

bool Sub14CUnknown18Class::Unknown_7E2080()
{
	Unknown_7E21F0();
	if (Unknown10.length() != 0) {
		Unknown30 = Unknown10.length();
		PostData = GlobalAlloc(GPTR, Unknown30 + 1);
		if (PostData == NULL) {
			return false;
		}
		lstrcpyA((char *)PostData, (const char *)Unknown10);
	}
	HRESULT hr = CreateURLMoniker(NULL, (const wchar_t *)Url, &Moniker);
	if (SUCCEEDED(hr)) {
		hr = CreateBindCtx(0, &Unknown24);
		if (SUCCEEDED(hr)) {
			hr = RegisterBindStatusCallback(Unknown24, this, NULL, 0);
			if (SUCCEEDED(hr)) {
				BIND_OPTS options;
				options.cbStruct = sizeof(BIND_OPTS);
				Unknown24->GetBindOptions(&options);
				options.dwTickCountDeadline = GetTickCount() + 10000;
				hr = Unknown24->SetBindOptions(&options);
			}
		}
	}
	return SUCCEEDED(hr);
}

void Sub14CUnknown18Class::Unknown_7E21F0()
{
	if (Unknown24 != NULL) {
		RevokeBindStatusCallback(Unknown24, this);
	}
	if (DownloadStream != NULL) {
		DownloadStream->Release();
		DownloadStream = NULL;
	}
	if (MemoryStream != NULL) {
		MemoryStream->Release();
		MemoryStream = NULL;
	}
	if (Unknown24 != NULL) {
		Unknown24->Release();
		Unknown24 = NULL;
	}
	if (Moniker != NULL) {
		Moniker->Release();
		Moniker = NULL;
	}
	if (PostData != NULL) {
		GlobalFree(PostData);
		PostData = NULL;
	}
	Unknown3C = 0;
	ErrorText = "";
	Unknown38 = 0;
	Unknown34 = false;
}

bool Sub14CUnknown18Class::Start_Request_No_Callback(int verb, const char *url, const char *query, bool async)
{
	Unknown35 = async;
	Unknown08 = verb;
	Url = url;
	Unknown10 = query;
	Unknown_7E2080();
	return SUCCEEDED(Moniker->BindToStorage(Unknown24, NULL, IID_IStream, (void **)&DownloadStream));
}

bool Sub14CUnknown18Class::Start_Request(int verb, const char *url, const char *query, bool async, RegistrationCallbackClass *callback)
{
	Callback = callback;
	Unknown35 = async;
	Unknown08 = verb;
	Url = url;
	Unknown10 = query;
	Unknown_7E2080();
	return SUCCEEDED(Moniker->BindToStorage(Unknown24, NULL, IID_IStream, (void **)&DownloadStream));
}

STDMETHODIMP Sub14CUnknown18Class::QueryInterface(REFIID riid, void **ppv)
{
	*ppv = NULL;
	if (riid == IID_IUnknown || riid == IID_IBindStatusCallback) {
		*ppv = (IBindStatusCallback *)this;
		AddRef();
		return S_OK;
	}
	if (riid == IID_IHttpNegotiate) {
		*ppv = (IHttpNegotiate *)this;
		AddRef();
		return S_OK;
	}
	return E_NOINTERFACE;
}

STDMETHODIMP Sub14CUnknown18Class::OnStartBinding(DWORD reserved, IBinding *binding)
{
	Pump_Messages();
	if (Binding != NULL) {
		Binding->Release();
	}
	Binding = binding;
	if (Binding != NULL) {
		Binding->AddRef();
	}
	return S_OK;
}

STDMETHODIMP Sub14CUnknown18Class::GetPriority(LONG *priority)
{
	return E_NOTIMPL;
}

STDMETHODIMP Sub14CUnknown18Class::OnLowResource(DWORD reserved)
{
	return E_NOTIMPL;
}

STDMETHODIMP Sub14CUnknown18Class::OnProgress(ULONG progress, ULONG progress_max, ULONG status, LPCWSTR status_text)
{
	char text[255] = "";
	Pump_Messages();
	lstrcpyA(text, Get_Status_Text(status));
	if (status == BINDSTATUS_REDIRECTING) {
		Unknown34 = true;
	}
	Notify_Progress(progress, progress_max, status);
	return S_OK;
}

const char *Sub14CUnknown18Class::Get_Status_Text(int status)
{
	switch (status) {
		case BINDSTATUS_REDIRECTING: return "Server redirecting client...";
		case BINDSTATUS_FINDINGRESOURCE: return "Finding resource...";
		case BINDSTATUS_CONNECTING: return "Connecting...";
		case BINDSTATUS_BEGINDOWNLOADDATA: return "Beginning to download data...";
		case BINDSTATUS_DOWNLOADINGDATA: return "Downloading data...";
		case BINDSTATUS_ENDDOWNLOADDATA: return "Ending data download...";
		case BINDSTATUS_BEGINDOWNLOADCOMPONENTS: return "Beginning to download components...";
		case BINDSTATUS_INSTALLINGCOMPONENTS: return "Installing components...";
		case BINDSTATUS_ENDDOWNLOADCOMPONENTS: return "Ending component download...";
		case BINDSTATUS_USINGCACHEDCOPY: return "Using cached copy...";
		case BINDSTATUS_SENDINGREQUEST: return "Sending request...";
		case BINDSTATUS_CLASSIDAVAILABLE: return "CLSID available...";
		case BINDSTATUS_MIMETYPEAVAILABLE: return "MIME type available...";
		case BINDSTATUS_CACHEFILENAMEAVAILABLE: return "Cache file name available...";
		default: return "Please Wait...";
	}
}

STDMETHODIMP Sub14CUnknown18Class::OnStopBinding(HRESULT result, LPCWSTR error)
{
	Pump_Messages();
	if (result == S_OK && MemoryStream != NULL) {
		LARGE_INTEGER zero;
		zero.QuadPart = 0;
		MemoryStream->Seek(zero, STREAM_SEEK_SET, NULL);
		Unknown_7E3090();
	} else {
		Notify_Error(result, error);
	}
	Unknown_7E21F0();
	return S_OK;
}

STDMETHODIMP Sub14CUnknown18Class::GetBindInfo(DWORD *flags, BINDINFO *info)
{
	Pump_Messages();
	if (Unknown34 && Unknown08 == BINDVERB_POST) {
		Unknown08 = BINDVERB_GET;
	}
	if (Unknown35) {
		*flags = BINDF_ASYNCHRONOUS | BINDF_ASYNCSTORAGE | BINDF_PULLDATA;
	} else {
		*flags = BINDF_PULLDATA;
	}
	*flags |= BINDF_GETNEWESTVERSION | BINDF_NOWRITECACHE;
	info->cbSize = sizeof(BINDINFO);
	info->dwBindVerb = Unknown08;
	info->szExtraInfo = NULL;
	memset(&info->stgmedData, 0, sizeof(STGMEDIUM));
	info->grfBindInfoF = 0;
	info->szCustomVerb = NULL;
	switch (Unknown08) {
		case BINDVERB_GET:
			break;
		case BINDVERB_POST:
			if (PostData != NULL) {
				info->stgmedData.tymed = TYMED_HGLOBAL;
				info->stgmedData.hGlobal = PostData;
				info->stgmedData.pUnkForRelease = (IBindStatusCallback *)this;
				AddRef();
				info->cbstgmedData = Unknown30;
			}
			break;
		default:
			return E_FAIL;
	}
	return S_OK;
}

STDMETHODIMP Sub14CUnknown18Class::OnDataAvailable(DWORD flags, DWORD size, FORMATETC *format, STGMEDIUM *medium)
{
	Pump_Messages();
	if ((flags & BSCF_FIRSTDATANOTIFICATION) && DownloadStream == NULL && medium->tymed == TYMED_ISTREAM) {
		DownloadStream = medium->pstm;
		if (DownloadStream != NULL) {
			DownloadStream->AddRef();
			CreateStreamOnHGlobal(NULL, TRUE, &MemoryStream);
		}
	}
	HRESULT hr;
	do {
		ULARGE_INTEGER count;
		count.QuadPart = 1;
		hr = DownloadStream->CopyTo(MemoryStream, count, NULL, NULL);
	} while (hr == S_OK);
	return S_OK;
}

STDMETHODIMP Sub14CUnknown18Class::OnObjectAvailable(REFIID riid, IUnknown *object)
{
	Pump_Messages();
	return E_NOTIMPL;
}

STDMETHODIMP Sub14CUnknown18Class::BeginningTransaction(LPCWSTR url, LPCWSTR headers, DWORD reserved, LPWSTR *additional_headers)
{
	Pump_Messages();
	if (additional_headers == NULL) {
		return E_POINTER;
	}
	*additional_headers = NULL;
	if (Unknown08 == BINDVERB_POST && PostData != NULL) {
		wchar_t text[] = L"Content-Type: application/x-www-form-urlencoded\r\n";
		LPWSTR copy = (LPWSTR)CoTaskMemAlloc((wcslen(text) + 1) * sizeof(wchar_t));
		if (copy == NULL) {
			return E_OUTOFMEMORY;
		}
		wcscpy(copy, text);
		*additional_headers = copy;
	}
	return S_OK;
}

STDMETHODIMP Sub14CUnknown18Class::OnResponse(DWORD code, LPCWSTR response_headers, LPCWSTR request_headers, LPWSTR *additional_headers)
{
	if (additional_headers == NULL) {
		return E_POINTER;
	}
	*additional_headers = NULL;
	return S_OK;
}

void Sub14CUnknown18Class::Pump_Messages()
{
	MSG msg;
	while (PeekMessageA(&msg, NULL, 0, 0, PM_NOREMOVE)) {
		GetMessageA(&msg, NULL, 0, 0);
		TranslateMessage(&msg);
		DispatchMessageA(&msg);
	}
}

HRESULT Sub14CUnknown18Class::Unknown_7E3090()
{
	if (Callback != NULL) {
		Callback->On_Complete();
	}
	return S_OK;
}

HRESULT Sub14CUnknown18Class::Notify_Progress(ULONG progress, ULONG progress_max, ULONG status)
{
	Unknown38 = status;
	if (Callback != NULL) {
		Callback->Unknown_5F00E0();
	}
	return S_OK;
}

HRESULT Sub14CUnknown18Class::Notify_Error(HRESULT result, LPCWSTR error)
{
	Unknown3C = result;
	if (error != NULL) {
		ErrorText = error;
	} else {
		ErrorText = "";
	}
	if (Callback != NULL) {
		Callback->On_Error();
	}
	return S_OK;
}

/*
** Reconstruction notes (XR2, 2026-11-09)
**
** The registration reader's download (Sub14CImplClass's member at +0x18): an IBindStatusCallback / IHttpNegotiate
** pair over CreateURLMoniker and BindToStorage, the reply copied into a stream on global memory (+0x1C) that
** unknown_7dfed0.cpp's 0x7DFED0 loads the DOMDocument from; a POST of the query (GetBindInfo's TYMED_HGLOBAL,
** BeginningTransaction's form-urlencoded header). Its own object: Sub14CImplClass's slots 0x2C / 0x34 call
** 0x7E2850 / 0x7E2430 out of line though this object expands both, and its literals (0xBA1034-0xBA11D4) follow
** unknown_7dfed0.obj's GUIDs. No __FILE__ or assert: the name is PROVISIONAL (D137), after its first function.
** 0x7E23B0, 0x7E3000, 0x7E3090, 0x7E30B0 and 0x7E30E0 have no callers: the slots expand them (/Ob2), the
** incremental link keeps them. 0x7E2290 / 0x7E2A80 are _bstr_t's operator= (char / wide) out of line;
** 0x7E3130-0x7E3150 the IHttpNegotiate thunks of QueryInterface / AddRef / Release.
*/
