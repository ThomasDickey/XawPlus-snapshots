Summary: Extended Athena widget set development package
%global AppProgram XawPlus
%global AppVersion 3.1.0
%global AppPatched 20261223
%global ActualProg c%{AppProgram}
# $XTermId: XawPlus.spec,v 1.14 2026/12/23 22:16:53 tom Exp $
Name: %{AppProgram}
Version: %{AppVersion}
Release: %{AppPatched}
License: X11
Group: Applications/Development
URL: https://invisible-island.net/archives/%{AppProgram}
Source0: %{AppProgram}-%{AppVersion}-%{AppPatched}.tgz
Packager: Thomas Dickey <dickey@invisible-island.net>

%package devel
Summary: Development files for %{name}
Requires: %{name}%{?_isa} = %{version}-%{release}

%description
XawPlus is a clone of the original Xaw library, providing a more up to date
look and some extensions to the original Athena widget set. This library is
as compatible as possible to the original. It should  be possible to compile
the source code of an Xaw client without any changes (except the include path
of the XawPlus header files) to get the new look of XawPlus to a client.

XawPlus makes it possible to use X PixMaps, tool tips, a truncate mechanism
for too-long label strings and UTF8-coded labels without changing the code of
your application.

%description devel
This package contains headers and libraries for developing with XawPlus

%prep

%define debug_package %{nil}

%setup -q -n %{AppProgram}-%{AppVersion}-%{AppPatched}

%build

INSTALL_PROGRAM='${INSTALL}' \
	%configure \
		--target %{_target_platform} \
		--prefix=%{_prefix} \
		--bindir=%{_bindir} \
		--libdir=%{_libdir} \
		--mandir=%{_mandir} \
		--with-shared \
		--disable-rpath-hack

make

%install
[ "$RPM_BUILD_ROOT" != "/" ] && rm -rf $RPM_BUILD_ROOT

make install		   DESTDIR=$RPM_BUILD_ROOT

chmod 755 $RPM_BUILD_ROOT%{_libdir}/lib%{AppProgram}.so.*
rm -f $RPM_BUILD_ROOT%{_libdir}/lib%{AppProgram}.la

%clean
[ "$RPM_BUILD_ROOT" != "/" ] && rm -rf $RPM_BUILD_ROOT

%files
%{_libdir}/lib%{AppProgram}.so.*

%files devel
%defattr(-,root,root)
%{_includedir}/X11/%{AppProgram}
%{_libdir}/lib%{AppProgram}.so

%changelog
# each patch should add its ChangeLog entries here

* Wed Dec 23 2026 Thomas E. Dickey
- testing XawPlus 3.1.0-20261223

* Wed Dec 23 2026 Thomas E. Dickey
- split out devel package

* Fri Jan 02 2015 Thomas Dickey
- initial version
