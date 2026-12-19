/* LaytonMiracleMask-Setup.exe: installs a playable Professor Layton and the Miracle Mask folder from the player's own copy.
 * It travels in the Windows ZIP beside LaytonMiracleMask.exe (the same program RecompLauncher uses). The window is the
 * Tales of Hearts R kit's setup design (design.h, languages.h); the steps run here, on a thread:
 *   1. checks the ROM (a 3DS title, decrypted, the European copy) and the compiler picked, if any
 *   2. copies the program and its files from beside the setup into the install folder
 *   3. runs <install>\LaytonMiracleMask.exe --prepare --game=<ROM>: it keeps the copy as game\game.3ds and recompiles it
 *      (with the compiler picked, else gcc/clang on PATH, else Zig downloaded into its scratch folder and deleted after)
 *   4. the program installs the DLL into recompiled\ and the 60 FPS cheat into cheats\ (its "progress" lines move the steps)
 *   5. a ROM an older setup put in game\ goes (the program plays game\game.3ds)
 * Nothing is written outside the install folder. Win32 only (mingw-w64 or llvm-mingw: see build_setup.sh).
 * The fields are kept in LaytonMiracleMask-Setup.ini. */
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define _WIN32_WINNT 0x0A00
#define WINVER 0x0A00
#define COBJMACROS
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <bcrypt.h>

#define ZAKURO_VERSION L"0.2.33"
#ifndef KIT_VERSION
#define KIT_VERSION L"1.2"   /* shown in the header: "<game> Recomp - v1.2"; build_setup.sh passes the release's */
#endif
#define WM_APP_OUT (WM_APP + 1)
#define WM_APP_DONE (WM_APP + 2)
#define WM_APP_STEP (WM_APP + 3)
#define STEPS 5
#define TITLE_ID 0x00040000000A8600ull   /* Professor Layton and the Miracle Mask, Europe: the 60 FPS cheat's copy */
enum { F_ROM, F_CC, F_DEST, NF };
enum { ID_EDIT=100, ID_BROWSE=120, ID_START=200, ID_OPEN, ID_KEEP, ID_LANG, ID_COPY, ID_LOG };
#include "languages.h"
#define GAME L"Professor Layton and the Miracle Mask"
#define REGION L"EUR"
#define ACCENT RGB(140,74,38)
#define BRIGHT RGB(242,178,92)
static HINSTANCE hinst;
static HWND hwnd,h_label[NF],h_edit[NF],h_browse[NF],h_keep,h_log,h_status,h_start,h_open;
static HFONT f_ui,f_title,f_small,f_mono,f_title2,f_title3,f_small2;
static UINT dpi = 96;
static HANDLE job;
static volatile LONG running, cancel;
static int finished_ok;
static wchar_t here[MAX_PATH], ini[MAX_PATH];
static wchar_t a_rom[MAX_PATH], a_cc[MAX_PATH], a_dest[MAX_PATH];    /* (the worker's copy of the fields) */

static int S(int v) { return MulDiv(v, dpi, 96); }
static int exists(const wchar_t *p) { return GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES; }
static int is_dir(const wchar_t *p) { DWORD a = GetFileAttributesW(p); return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY); }
static void get_text(int i, wchar_t *out, int n) {
	GetWindowTextW(h_edit[i], out, n);
	wchar_t *e = out + wcslen(out); while (e > out && (e[-1] == L' ' || e[-1] == L'"' || e[-1] == L'\\')) *--e = 0;
	wchar_t *s = out; while (*s == L' ' || *s == L'"') s++; memmove(out, s, (wcslen(s) + 1) * sizeof *s);
}
static void full(const wchar_t *rel, wchar_t *out) { wchar_t t[MAX_PATH * 2]; swprintf(t, MAX_PATH * 2, L"%ls\\%ls", here, rel); if (!GetFullPathNameW(t, MAX_PATH, out, NULL)) wcscpy(out, t); }

static HFONT make_font(int pt, int weight, const wchar_t *face) {
	NONCLIENTMETRICSW m = { .cbSize = sizeof m }; SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof m, &m, 0);
	LOGFONTW lf = m.lfMessageFont; lf.lfHeight = -MulDiv(pt, dpi, 72); lf.lfWeight = weight; if (face) wcscpy(lf.lfFaceName, face);
	return CreateFontIndirectW(&lf);
}

#include "design.h"

static void append(const wchar_t *s) {
	size_t n = wcslen(s); wchar_t *c = malloc((n * 2 + 1) * sizeof *c), *w = c; if (!c) return;
	for (size_t i = 0; i < n; i++) { if (s[i] == L'\r') continue; if (s[i] == L'\n') *w++ = L'\r'; *w++ = s[i]; }
	*w = 0;
	int len = GetWindowTextLengthW(h_log);
	if (len > 1500000) { SendMessageW(h_log, EM_SETSEL, 0, len / 2); SendMessageW(h_log, EM_REPLACESEL, FALSE, (LPARAM)L""); len = GetWindowTextLengthW(h_log); }
	SendMessageW(h_log, EM_SETSEL, len, len); SendMessageW(h_log, EM_REPLACESEL, FALSE, (LPARAM)c);
	free(c);
}

/* ---- the log, from any thread */
static void post(const wchar_t *fmt, ...) {
	wchar_t buf[2048]; va_list ap; va_start(ap, fmt); vswprintf(buf, 2048, fmt, ap); va_end(ap);
	PostMessageW(hwnd, WM_APP_OUT, 0, (LPARAM)_wcsdup(buf));
}
/* the same, but in place of the log's last line (a count or a percentage that keeps moving) */
static void post_over(const wchar_t *line) {
	size_t n = wcslen(line); wchar_t *c = malloc((n + 2) * sizeof *c); if (!c) return;
	wcscpy(c, line); wcscat(c, L"\n");
	PostMessageW(hwnd, WM_APP_OUT, 1, (LPARAM)c);
}
/* removes the log's last line (the text after the last line break but one) */
static void drop_last_line(void) {
	int len = GetWindowTextLengthW(h_log); if (len <= 0) return;
	wchar_t *all = malloc((len + 1) * sizeof *all); if (!all) return;
	GetWindowTextW(h_log, all, len + 1);
	int end = len; if (end >= 2 && all[end - 2] == L'\r' && all[end - 1] == L'\n') end -= 2;
	int start = end; while (start > 0 && all[start - 1] != L'\n') start--;
	free(all);
	SendMessageW(h_log, EM_SETSEL, start, len); SendMessageW(h_log, EM_REPLACESEL, FALSE, (LPARAM)L"");
}
/* ---- the ROM: NCSD (.cci/.3ds) or a bare NCCH (.cxi); its first partition's program id, and whether it is decrypted */
static int read_rom(const wchar_t *path, unsigned long long *id, int *decrypted) {
	HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
	if (f == INVALID_HANDLE_VALUE) return 0;
	unsigned char h[0x200]; DWORD n = 0; LONGLONG off = 0; int ok = 0;
	if (ReadFile(f, h, sizeof h, &n, NULL) && n == sizeof h) {
		if (!memcmp(h + 0x100, "NCSD", 4)) {
			off = (LONGLONG)(*(unsigned *)(h + 0x120)) * 0x200;
			LARGE_INTEGER li; li.QuadPart = off; SetFilePointerEx(f, li, NULL, FILE_BEGIN);
			ok = ReadFile(f, h, sizeof h, &n, NULL) && n == sizeof h;
		} else ok = 1;
		if (ok && !memcmp(h + 0x100, "NCCH", 4)) { memcpy(id, h + 0x118, 8); *decrypted = (h[0x18F] & 4) != 0; } else ok = 0;
	}
	CloseHandle(f);
	return ok;
}

/* ---- the program files that travel with the setup in the ZIP, copied into the install folder */
static const wchar_t *PROGRAM_FILES[] = { L"LaytonMiracleMask.exe", L"SDL3.dll", L"SDL3-LICENSE.txt", L"Zakuro-LICENSE.txt", L"LICENSE", L"README.md", 0 };
#define GAME_EXE PROGRAM_FILES[0]

/* an environment block: this process's, without the names in drop and with the given NAME=value pairs (NULL-terminated lists) */
static wchar_t *make_env(const wchar_t **set, const wchar_t **drop) {
	wchar_t *cur = GetEnvironmentStringsW(); size_t total = 0;
	for (wchar_t *p = cur; *p; p += wcslen(p) + 1) total += wcslen(p) + 1;
	for (int i = 0; set[i]; i++) total += wcslen(set[i]) + 1;
	wchar_t *out = malloc((total + 2) * sizeof *out), *w = out;
	for (wchar_t *p = cur; *p; p += wcslen(p) + 1) {
		int skip = 0;
		for (int i = 0; set[i] && !skip; i++) { const wchar_t *eq = wcschr(set[i], L'='); size_t k = eq - set[i] + 1; if (!_wcsnicmp(p, set[i], k)) skip = 1; }
		for (int i = 0; drop[i] && !skip; i++) { size_t k = wcslen(drop[i]); if (!_wcsnicmp(p, drop[i], k) && p[k] == L'=') skip = 1; }
		if (!skip) { wcscpy(w, p); w += wcslen(p) + 1; }
	}
	for (int i = 0; set[i]; i++) { wcscpy(w, set[i]); w += wcslen(set[i]) + 1; }
	*w = 0;
	FreeEnvironmentStringsW(cur);
	return out;
}

static void mkdirs(const wchar_t *dir) { SHCreateDirectoryExW(NULL, dir, NULL); }
static int step(int n) { PostMessageW(hwnd, WM_APP_STEP, n, 0); post(L"%ls\n", T->steps[n]); return !cancel; }

/* one line of the program's output. "progress <0..1> <what>" moves the steps; a line that only counts on from the one
   before ("Compiling native code (12/40)", "Downloading the C compiler (Zig, 55%)") takes its place in the log;
   anything else (notes, errors) goes to the log as it is */
static int shown_stage;
static wchar_t last_what[256];
static void on_line(const wchar_t *line) {
	if (!*line) return;
	if (wcsncmp(line, L"progress ", 9)) { last_what[0] = 0; post(L"%ls\n", line); return; }
	wchar_t *rest; double p = wcstod(line + 9, &rest); while (*rest == L' ') rest++;
	int want = p >= 0.92 ? 3 : p >= 0.1 ? 2 : 1;
	if (want > shown_stage) { shown_stage = want; step(want); last_what[0] = 0; }
	/* what the line is about: its text before " (" */
	wchar_t what[256]; const wchar_t *paren = wcsstr(rest, L" ("); size_t k = paren ? (size_t)(paren - rest) : wcslen(rest);
	if (k > 255) k = 255;
	wcsncpy(what, rest, k); what[k] = 0;
	wchar_t text[600]; swprintf(text, 600, L"  %ls", rest);
	if (paren && !wcscmp(what, last_what)) post_over(text);
	else { wcscpy(last_what, paren ? what : L""); post(L"%ls\n", text); }
}

/* runs the game's program, its output into the log line by line; in the job (closing the window stops it and its compilers) */
static int run_child(wchar_t *cmd, const wchar_t *cwd, wchar_t *env) {
	SECURITY_ATTRIBUTES sa = { sizeof sa, NULL, TRUE };
	HANDLE rd, wr; if (!CreatePipe(&rd, &wr, &sa, 0)) return -1;
	SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
	STARTUPINFOW si = { .cb = sizeof si, .dwFlags = STARTF_USESTDHANDLES, .hStdOutput = wr, .hStdError = wr, .hStdInput = GetStdHandle(STD_INPUT_HANDLE) };
	PROCESS_INFORMATION pi;
	if (!CreateProcessW(NULL, cmd, NULL, NULL, TRUE, CREATE_NO_WINDOW | CREATE_SUSPENDED | CREATE_UNICODE_ENVIRONMENT, env, cwd, &si, &pi)) {
		post(L"could not start %ls (error %lu)\n", cmd, GetLastError()); CloseHandle(rd); CloseHandle(wr); return -1;
	}
	AssignProcessToJobObject(job, pi.hProcess); ResumeThread(pi.hThread); CloseHandle(pi.hThread); CloseHandle(wr);
	static char line[16384]; int n_line = 0; char buf[4096]; DWORD n;
	static wchar_t wline[16384];
	for (;;) {
		int more = ReadFile(rd, buf, sizeof buf, &n, NULL) && n;
		for (DWORD i = 0; more && i < n; i++) {
			if (buf[i] == '\n' || n_line == (int)sizeof line - 1) {
				if (n_line && line[n_line - 1] == '\r') n_line--;
				int wn = MultiByteToWideChar(CP_UTF8, 0, line, n_line, wline, 16383); wline[wn] = 0;
				on_line(wline); n_line = 0;
				if (buf[i] == '\n') continue;
			}
			line[n_line++] = buf[i];
		}
		if (!more) break;
	}
	if (n_line) { int wn = MultiByteToWideChar(CP_UTF8, 0, line, n_line, wline, 16383); wline[wn] = 0; on_line(wline); }
	CloseHandle(rd);
	WaitForSingleObject(pi.hProcess, INFINITE);
	DWORD code = 1; GetExitCodeProcess(pi.hProcess, &code); CloseHandle(pi.hProcess);
	return (int)code;
}

/* the install: the program files from beside the setup into the install folder, then the program's own --prepare
   (the same one RecompLauncher runs): it checks the copy, keeps it in game\, recompiles it (downloading Zig into its
   scratch folder when there is no compiler), installs the library and the 60 FPS cheat, and cleans up after itself */
static DWORD WINAPI worker(LPVOID arg) {
	(void)arg;
	int ok = 0;
	wchar_t t[MAX_PATH * 2], from[MAX_PATH], exe[MAX_PATH];
	unsigned long long id = 0; int decrypted = 0;
	shown_stage = 0; last_what[0] = 0;
	/* 1 */
	step(0);
	if (!read_rom(a_rom, &id, &decrypted)) { post(L"ERROR: %ls is not a 3DS game (no NCSD / NCCH header)\n", a_rom); goto end; }
	if (!decrypted) { post(L"ERROR: this copy is encrypted. The setup needs a decrypted one (GodMode9's \"Decrypt\", or a tool such as 3dstool / Batch CIA 3DS Decryptor).\n"); goto end; }
	post(L"  title %016llX\n", id);
	if (id != TITLE_ID) { post(L"ERROR: this is not the European copy of %ls (title %016llX). This kit needs the one with title %016llX.\n", GAME, id, TITLE_ID); goto end; }
	if (*a_cc && !exists(a_cc)) { post(L"ERROR: compiler not found: %ls\n", a_cc); goto end; }
	if (*a_cc) post(L"  compiler: %ls\n", a_cc); else post(L"  compiler: gcc or clang on this PC, else Zig (downloaded for this build only, about 100 MB)\n");
	for (int i = 0; PROGRAM_FILES[i]; i++) {
		full(PROGRAM_FILES[i], from);
		if (!exists(from) && i < 2) { post(L"ERROR: %ls is missing beside the setup. Extract the whole ZIP and run the setup from that folder.\n", PROGRAM_FILES[i]); goto end; }
	}
	/* 2 */
	if (!step(1)) goto end;
	mkdirs(a_dest);
	for (int i = 0; PROGRAM_FILES[i]; i++) {
		full(PROGRAM_FILES[i], from); swprintf(t, MAX_PATH, L"%ls\\%ls", a_dest, PROGRAM_FILES[i]);
		if (!exists(from) || !_wcsicmp(from, t)) continue;   /* (installing into the extracted folder itself) */
		if (!CopyFileW(from, t, FALSE)) { post(L"ERROR: could not copy %ls (error %lu; is the game open?)\n", PROGRAM_FILES[i], GetLastError()); goto end; }
		post(L"  %ls\n", PROGRAM_FILES[i]);
	}
	/* 3, 4: the program's --prepare, in the install folder; RecompLauncher's variables would send its data elsewhere */
	swprintf(exe, MAX_PATH, L"%ls\\%ls", a_dest, GAME_EXE);
	{
		static wchar_t e_cc[MAX_PATH + 24], cmd[4 * MAX_PATH];
		swprintf(e_cc, MAX_PATH + 24, L"ZAKURO_PREPARE_CC=%ls", a_cc);
		const wchar_t *set[] = { e_cc, 0 };
		const wchar_t *drop[] = { L"RECOMPLAUNCHER", L"RECOMPLAUNCHER_DATA", L"RECOMPLAUNCHER_MODE", 0 };
		wchar_t *env = make_env(*a_cc ? set : set + 1, drop);
		swprintf(cmd, 4 * MAX_PATH, L"\"%ls\" --prepare \"--game=%ls\"", exe, a_rom);
		int rc = run_child(cmd, a_dest, env);
		free(env);
		if (cancel) goto end;
		if (rc) { post(L"ERROR: the recompile stopped (code %d): see the messages above\n", rc); goto end; }
	}
	/* 5: the copy the program keeps is game\game.3ds; a ROM an older setup put in game\ is no longer needed */
	step(4);
	{
		swprintf(t, MAX_PATH, L"%ls\\game\\*", a_dest);
		WIN32_FIND_DATAW fd; HANDLE h = FindFirstFileW(t, &fd);
		if (h != INVALID_HANDLE_VALUE) {
			do {
				if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY || !_wcsicmp(fd.cFileName, L"game.3ds")) continue;
				const wchar_t *dot = wcsrchr(fd.cFileName, L'.');
				if (!dot || (_wcsicmp(dot, L".cci") && _wcsicmp(dot, L".3ds") && _wcsicmp(dot, L".cxi") && _wcsicmp(dot, L".cia"))) continue;
				swprintf(t, MAX_PATH, L"%ls\\game\\%ls", a_dest, fd.cFileName);
				if (!_wcsicmp(t, a_rom)) continue;   /* (never the file the player picked) */
				if (DeleteFileW(t)) post(L"  removed the old copy game\\%ls (the game uses game\\game.3ds)\n", fd.cFileName);
			} while (FindNextFileW(h, &fd));
			FindClose(h);
		}
	}
	ok = 1;
end:
	PostMessageW(hwnd, WM_APP_DONE, ok, 0);
	return 0;
}

/* ---- the window */
static int pick_folder(const wchar_t *title, wchar_t *out) {
	IFileOpenDialog *d; int ok = 0;
	if (FAILED(CoCreateInstance(&CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, &IID_IFileOpenDialog, (void **)&d))) return 0;
	DWORD o; IFileOpenDialog_GetOptions(d, &o); IFileOpenDialog_SetOptions(d, o | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM);
	if (title && *title) IFileOpenDialog_SetTitle(d, title);
	wchar_t start[MAX_PATH]; wcscpy(start, out);
	while (*start && !is_dir(start)) { wchar_t *s = wcsrchr(start, L'\\'); if (!s) { *start = 0; break; } *s = 0; }   /* (the nearest folder that exists) */
	if (*start) { IShellItem *f; if (SUCCEEDED(SHCreateItemFromParsingName(start, NULL, &IID_IShellItem, (void **)&f))) { IFileOpenDialog_SetFolder(d, f); IShellItem_Release(f); } }
	if (SUCCEEDED(IFileOpenDialog_Show(d, hwnd))) {
		IShellItem *r; if (SUCCEEDED(IFileOpenDialog_GetResult(d, &r))) {
			wchar_t *p; if (SUCCEEDED(IShellItem_GetDisplayName(r, SIGDN_FILESYSPATH, &p))) { wcsncpy(out, p, MAX_PATH - 1); out[MAX_PATH - 1] = 0; CoTaskMemFree(p); ok = 1; }
			IShellItem_Release(r);
		}
	}
	IFileOpenDialog_Release(d);
	return ok;
}
static int pick_file(int which, wchar_t *out) {
	wchar_t buf[MAX_PATH]; wcscpy(buf, out);
	OPENFILENAMEW o = { .lStructSize = sizeof o, .hwndOwner = hwnd, .lpstrFile = buf, .nMaxFile = MAX_PATH, .Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR };
	o.lpstrTitle = T->label[which];
	o.lpstrFilter = which == F_ROM ? L"3DS game (*.cci, *.3ds, *.cxi)\0*.cci;*.3ds;*.cxi\0All files\0*.*\0" : L"C compiler (clang.exe, gcc.exe, zig.exe)\0clang.exe;gcc.exe;zig.exe;*clang.exe;*gcc.exe\0All files\0*.*\0";
	if (!GetOpenFileNameW(&o)) return 0;
	wcscpy(out, buf); return 1;
}

static const wchar_t *KEYS[NF] = { L"rom", L"cc", L"dest" };
static void load_fields(void) {
	wchar_t v[MAX_PATH], t[MAX_PATH];
	for (int i = 0; i < NF; i++) { GetPrivateProfileStringW(L"setup", KEYS[i], L"", v, MAX_PATH, ini); SetWindowTextW(h_edit[i], v); }
	CheckDlgButton(hwnd, ID_KEEP, GetPrivateProfileIntW(L"setup", L"keep", 0, ini) ? BST_CHECKED : BST_UNCHECKED);
	GetPrivateProfileStringW(L"setup", L"lang", L"en", v, 8, ini);
	for (int i = 0; i < LANGS; i++) { SendMessageW(lang, CB_ADDSTRING, 0, (LPARAM)languages[i].name); if (!_wcsicmp(v, languages[i].code)) T = &languages[i]; }
	SendMessageW(lang, CB_SETCURSEL, T - languages, 0);
	if (!GetWindowTextLengthW(h_edit[F_ROM])) {   /* (a ROM beside the kit) */
		const wchar_t *pats[] = { L"..\\*Miracle Mask*.cci", L"..\\*Miracle Mask*.3ds", L"*Miracle Mask*.cci", L"*Miracle Mask*.3ds", 0 };
		for (int i = 0; pats[i]; i++) {
			wchar_t pat[MAX_PATH]; full(pats[i], pat); WIN32_FIND_DATAW fd; HANDLE h = FindFirstFileW(pat, &fd);
			if (h != INVALID_HANDLE_VALUE) { wchar_t *s = wcsrchr(pat, L'\\'); *s = 0; swprintf(t, MAX_PATH, L"%ls\\%ls", pat, fd.cFileName); FindClose(h); SetWindowTextW(h_edit[F_ROM], t); break; }
		}
	}
	if (!GetWindowTextLengthW(h_edit[F_DEST])) { full(L"..\\LaytonMiracleMask", t); SetWindowTextW(h_edit[F_DEST], t); }
}
static void save_fields(void) {
	wchar_t v[MAX_PATH];
	for (int i = 0; i < NF; i++) { get_text(i, v, MAX_PATH); WritePrivateProfileStringW(L"setup", KEYS[i], v, ini); }
	WritePrivateProfileStringW(L"setup", L"keep", IsDlgButtonChecked(hwnd, ID_KEEP) ? L"1" : L"0", ini);
	WritePrivateProfileStringW(L"setup", L"lang", T->code, ini);
}
static void enable_inputs(BOOL on) { for (int i = 0; i < NF; i++) { EnableWindow(h_edit[i], on); EnableWindow(h_browse[i], on); } EnableWindow(h_keep, on); EnableWindow(h_start, on); EnableWindow(lang, on); }

static void start(void) {
	get_text(F_ROM, a_rom, MAX_PATH); get_text(F_CC, a_cc, MAX_PATH); get_text(F_DEST, a_dest, MAX_PATH);
	if (!*a_rom || !exists(a_rom)) { MessageBoxW(hwnd, T->need[F_ROM], T->title, MB_ICONWARNING); SetFocus(h_edit[F_ROM]); return; }
	if (!*a_dest) { MessageBoxW(hwnd, T->need[F_DEST], T->title, MB_ICONWARNING); SetFocus(h_edit[F_DEST]); return; }
	wchar_t d[MAX_PATH]; if (GetFullPathNameW(a_dest, MAX_PATH, d, NULL)) wcscpy(a_dest, d);
	if (wcslen(a_dest) > MAX_PATH - 80) { MessageBoxW(hwnd, T->longpath, T->title, MB_ICONWARNING); return; }
	save_fields();
	if (!job) {
		job = CreateJobObjectW(NULL, NULL);
		JOBOBJECT_EXTENDED_LIMIT_INFORMATION li = { 0 }; li.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
		SetInformationJobObject(job, JobObjectExtendedLimitInformation, &li, sizeof li);
	}
	running = 1; cancel = 0; finished_ok = 0; failed = 0; stage = 0;
	SetWindowTextW(h_log, L""); ShowWindow(h_open, SW_HIDE); enable_inputs(FALSE); refresh_status();
	HANDLE t = CreateThread(NULL, 0, worker, NULL, 0, NULL); if (t) CloseHandle(t);
}
static void open_dest(int play) {
	wchar_t v[MAX_PATH], p[MAX_PATH]; get_text(F_DEST, v, MAX_PATH);
	if (play) { swprintf(p, MAX_PATH, L"%ls\\LaytonMiracleMask.exe", v); ShellExecuteW(hwnd, L"open", p, NULL, v, SW_SHOWNORMAL); }
	else ShellExecuteW(hwnd, L"open", v, NULL, NULL, SW_SHOWNORMAL);
}
static HWND mk(const wchar_t *cls, DWORD style, DWORD ex, int id) { return CreateWindowExW(ex, cls, L"", WS_CHILD | WS_VISIBLE | style, 0, 0, 10, 10, hwnd, (HMENU)(INT_PTR)id, hinst, NULL); }

static LRESULT CALLBACK wndproc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
	switch (msg) {
	case WM_CREATE:
		hwnd = h;
		surface = CreateSolidBrush(BG); consoleBg = CreateSolidBrush(PANEL);
		lang = mk(L"COMBOBOX", CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS | WS_TABSTOP | WS_VSCROLL, 0, ID_LANG);
		for (int i = 0; i < NF; i++) {
			h_label[i] = mk(L"STATIC", SS_LEFT | SS_NOPREFIX, 0, 0);
			h_edit[i] = mk(L"EDIT", ES_AUTOHSCROLL | WS_TABSTOP, 0, ID_EDIT + i);
			SendMessageW(h_edit[i], EM_SETLIMITTEXT, MAX_PATH - 1, 0);
			h_browse[i] = mk(L"BUTTON", BS_OWNERDRAW | WS_TABSTOP, 0, ID_BROWSE + i);
		}
		h_keep = mk(L"BUTTON", BS_AUTOCHECKBOX | WS_TABSTOP, 0, ID_KEEP); ShowWindow(h_keep, SW_HIDE);   /* (the program cleans its build files itself) */
		copyBtn = mk(L"BUTTON", BS_OWNERDRAW | WS_TABSTOP, 0, ID_COPY);
		h_log = mk(L"EDIT", ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | WS_VSCROLL | WS_TABSTOP, 0, ID_LOG);
		SendMessageW(h_log, EM_SETLIMITTEXT, 0, 0);
		h_status = mk(L"STATIC", SS_LEFT | SS_CENTERIMAGE | SS_NOPREFIX, 0, 0);
		h_open = mk(L"BUTTON", BS_OWNERDRAW | WS_TABSTOP, 0, ID_OPEN); ShowWindow(h_open, SW_HIDE);
		h_start = mk(L"BUTTON", BS_OWNERDRAW | WS_TABSTOP, 0, ID_START);
		set_fonts(); load_fields(); apply_texts(); layout();
		return 0;
	case WM_DPICHANGED: {
		RECT *r = (RECT *)lp;
		dpi = fit_dpi(HIWORD(wp), MonitorFromRect(r, MONITOR_DEFAULTTONEAREST));
		RECT size = { 0, 0, S(WIDE), S(HIGH) };
		AdjustWindowRectExForDpi(&size, (DWORD)GetWindowLongW(h, GWL_STYLE), FALSE, 0, HIWORD(wp));
		SetWindowPos(h, NULL, r->left, r->top, size.right - size.left, size.bottom - size.top, SWP_NOZORDER | SWP_NOACTIVATE);
		set_fonts(); layout(); return 0;
	}
	case WM_PAINT: { PAINTSTRUCT ps; HDC dc = BeginPaint(h, &ps); paint(dc); EndPaint(h, &ps); return 0; }
	case WM_MEASUREITEM: ((MEASUREITEMSTRUCT *)lp)->itemHeight = S(25); return TRUE;
	case WM_DRAWITEM: if (wp == ID_LANG) { draw_language((DRAWITEMSTRUCT *)lp); return TRUE; } draw_button((DRAWITEMSTRUCT *)lp); return TRUE;
	case WM_TIMER: if (wp == 42) { KillTimer(h, 42); SetWindowTextW(copyBtn, T->copy); } return 0;
	case WM_CTLCOLORSTATIC: case WM_CTLCOLOREDIT: case WM_CTLCOLORBTN: {
		HWND ctrl = (HWND)lp; HDC dc = (HDC)wp;
		if (ctrl == h_log) { SetBkColor(dc, PANEL); SetTextColor(dc, RGB(216, 231, 244)); return (LRESULT)consoleBg; }
		for (int i = 0; i < NF; i++) if (ctrl == h_edit[i]) { SetBkColor(dc, WHITE); SetTextColor(dc, INK); return (LRESULT)GetStockObject(WHITE_BRUSH); }
		if (ctrl == lang) break;
		SetBkColor(dc, BG); SetTextColor(dc, ctrl == h_status ? (failed ? RGB(175, 40, 63) : ACCENT) : INK);
		return (LRESULT)surface;
	}
	case WM_COMMAND: {
		int id = LOWORD(wp);
		if (id == ID_LANG && HIWORD(wp) == CBN_SELCHANGE) {
			int n = (int)SendMessageW(lang, CB_GETCURSEL, 0, 0);
			if (n >= 0 && n < LANGS) { T = &languages[n]; apply_texts(); WritePrivateProfileStringW(L"setup", L"lang", T->code, ini); }
			return 0;
		}
		if (id == ID_COPY) { copy_log(); return 0; }
		if (id >= ID_EDIT && id < ID_EDIT + NF && (HIWORD(wp) == EN_SETFOCUS || HIWORD(wp) == EN_KILLFOCUS)) InvalidateRect(h, NULL, FALSE);
		if (finished_ok && (id == ID_KEEP || (id >= ID_EDIT && id < ID_EDIT + NF && HIWORD(wp) == EN_CHANGE))) {
			finished_ok = 0; stage = 0; ShowWindow(h_open, SW_HIDE); refresh_status(); SetWindowTextW(h_start, T->start);
		}
		if (id >= ID_BROWSE && id < ID_BROWSE + NF) {
			int i = id - ID_BROWSE; wchar_t v[MAX_PATH]; get_text(i, v, MAX_PATH);
			if (i == F_DEST ? pick_folder(T->label[i], v) : pick_file(i, v)) {
				if (i == F_DEST) {   /* (a parent chosen: the game gets a folder of its own in it, unless it is one already) */
					wchar_t exe[MAX_PATH]; swprintf(exe, MAX_PATH, L"%ls\\LaytonMiracleMask.exe", v); size_t n = wcslen(v);
					if (n + 20 >= MAX_PATH) { MessageBoxW(hwnd, T->longpath, T->title, MB_ICONWARNING); return 0; }
					if (!exists(exe) && (n < 20 || _wcsicmp(v + n - 19, L"\\LaytonMiracleMask"))) wcscat(v, v[n - 1] == L'\\' ? L"LaytonMiracleMask" : L"\\LaytonMiracleMask");
				}
				SetWindowTextW(h_edit[i], v);
			}
		} else if (id == ID_START) { if (finished_ok) open_dest(1); else if (!running) start(); }
		else if (id == ID_OPEN) open_dest(0);
		return 0;
	}
	case WM_APP_OUT: { wchar_t *w = (wchar_t *)lp; if (wp) drop_last_line(); append(w); free(w); return 0; }
	case WM_APP_STEP: stage = (int)wp + 1; refresh_status(); return 0;
	case WM_APP_DONE:
		running = 0; enable_inputs(TRUE);
		finished_ok = (int)wp; failed = !finished_ok;
		if (failed) MessageBeep(MB_ICONWARNING);
		ShowWindow(h_open, finished_ok ? SW_SHOW : SW_HIDE);
		SetWindowTextW(h_start, finished_ok ? T->play : T->start);
		refresh_status();
		return 0;
	case WM_CLOSE:
		if (running && MessageBoxW(h, T->quit_q, T->title, MB_YESNO | MB_ICONQUESTION) != IDYES) return 0;
		cancel = 1; if (job) CloseHandle(job);   /* (closing the job stops 3dsrecomp, curl and the compilers) */
		save_fields(); DestroyWindow(h); return 0;
	case WM_DESTROY: DeleteObject(surface); DeleteObject(consoleBg); PostQuitMessage(0); return 0;
	}
	return DefWindowProcW(h, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE hi, HINSTANCE prev, PWSTR cmdline, int show) {
	(void)prev; (void)cmdline;
	hinst = hi;
	SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
	CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
	INITCOMMONCONTROLSEX icc = { sizeof icc, ICC_STANDARD_CLASSES }; InitCommonControlsEx(&icc);
	GetModuleFileNameW(NULL, here, MAX_PATH); wchar_t *sl = wcsrchr(here, L'\\'); if (sl) *sl = 0;
	swprintf(ini, MAX_PATH, L"%ls\\LaytonMiracleMask-Setup.ini", here);
	WNDCLASSW wc = { .lpfnWndProc = wndproc, .hInstance = hi, .hCursor = LoadCursor(NULL, IDC_ARROW), .hbrBackground = NULL,
	                 .lpszClassName = L"LaytonSetup", .hIcon = LoadIconW(hi, MAKEINTRESOURCEW(1)) };
	RegisterClassW(&wc);
	dpi = fit_dpi(GetDpiForSystem(), MonitorFromPoint((POINT){ 0, 0 }, MONITOR_DEFAULTTOPRIMARY));
	RECT r = { 0, 0, S(WIDE), S(HIGH) }; DWORD st = WS_CLIPCHILDREN | WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
	AdjustWindowRectExForDpi(&r, st, FALSE, 0, GetDpiForSystem());
	HWND w = CreateWindowExW(0, L"LaytonSetup", T->title, st, CW_USEDEFAULT, CW_USEDEFAULT, r.right - r.left, r.bottom - r.top, NULL, NULL, hi, NULL);
	UINT wd = fit_dpi(GetDpiForWindow(w), MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST));
	if (wd != dpi) { dpi = wd; r = (RECT){ 0, 0, S(WIDE), S(HIGH) }; AdjustWindowRectExForDpi(&r, st, FALSE, 0, GetDpiForSystem()); SetWindowPos(w, NULL, 0, 0, r.right - r.left, r.bottom - r.top, SWP_NOMOVE | SWP_NOZORDER); set_fonts(); layout(); }
	RECT wa, wr;
	if (SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0) && GetWindowRect(w, &wr))
		SetWindowPos(w, NULL, wa.left + (wa.right - wa.left - wr.right + wr.left) / 2, wa.top + (wa.bottom - wa.top - wr.bottom + wr.top) / 2, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
	ShowWindow(w, show); UpdateWindow(w);
	MSG m;
	while (GetMessageW(&m, NULL, 0, 0)) { if (!IsDialogMessageW(w, &m)) { TranslateMessage(&m); DispatchMessageW(&m); } }
	CoUninitialize();
	return 0;
}
