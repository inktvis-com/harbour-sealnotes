%define __provides_exclude_from ^%{_datadir}/%{name}.*$
%define __requires_exclude_from ^%{_datadir}/%{name}.*$

Name:       harbour-sealnotes
Summary:    Bear-like Markdown notes for Sailfish OS
Version:    0.1.0
Release:    1
License:    MIT
URL:        https://github.com/inktvis-com/harbour-sealnotes
Source0:    %{name}-%{version}.tar.gz

Requires:   sailfishsilica-qt5 >= 0.10.9
BuildRequires:
  pkgconfig(Qt5Core)
  pkgconfig(Qt5Gui)
  pkgconfig(Qt5Qml)
  pkgconfig(Qt5Quick)
  pkgconfig(sailfishapp) >= 1.0.2

%description
Seal Notes is a minimalist, Bear-inspired Markdown note-taking app.
Notes are stored as plain .md files in ~/.harbour-sealnotes/ so you
own your data. Features inline tags, pinning, trash, search, live
preview and sharing.

%prep
%setup -q -n %{name}-%{version}

%build
%qmake5 CONFIG+=release
make %{?_smp_mflags}

%install
rm -rf %{buildroot}
%qmake5_install

%files
%defattr(-,root,root,-)
%{_bindir}/%{name}
%{_datadir}/%{name}/
%{_datadir}/applications/%{name}.desktop
%{_datadir}/icons/hicolor/86x86/apps/%{name}.png
%{_datadir}/icons/hicolor/108x108/apps/%{name}.png
%{_datadir}/icons/hicolor/128x128/apps/%{name}.png
