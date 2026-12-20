Name:           show
Version:        0.0.1
Release:        alt1
Group:          Other
License:        MIT
URL:            https://uneex.org/LecturesCMC/LinuxApplicationDevelopment2026/03_Packaging
Source:         %name-%version.tar.gz
Summary:        Terminal file viewer
BuildRequires:  libncursesw-devel

%description
Simple terminal file viewer using ncurses.

%prep
%setup

%build
make

%install
make install DESTDIR=%buildroot

%files
%_bindir/Show

%changelog
* Sun Dec 20 2026 smur <smur352@gmail.com> 0.0.1-alt1
- Initial package
