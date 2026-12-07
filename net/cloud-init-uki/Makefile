# Interim home for UKI's pfSense cloud-init port. Structured to move
# wholesale into the poudriere ports tree later (e.g. as net/uki-cloud-init)
# with no logic changes -- it fetches a tagged release of uki-code/cloud-init
# externally via USE_GITHUB, the same way the real upstream FreeBSD port
# (freebsd/freebsd-ports:net/cloud-init) fetches canonical/cloud-init, even
# though both repos happen to be the same checkout during development.
#
# Adapted from that real port's own Makefile (fetched in full while planning
# this) rather than invented from scratch -- see files/ for the
# patches carried over near-verbatim from it.

PORTNAME=	cloud-init-uki
# Version. A fork release is the git tag <upstream>+uki<N> in uki-code/cloud-init;
# its package version is <upstream>.<N> (pkg versions can't carry "+"), e.g.
# 24.4.1+uki1 -> 24.4.1.1. The tag (GH_TAGNAME below) is derived from these,
# so the two can't drift: poudriere, its package-repository fetch and pkg
# upgrade all see a new release only through a new version.
#   New fork release:      bump UKI_RELEASE (and reset PORTREVISION to 0).
#   Rebase onto upstream:  set UPSTREAM_VERSION, UKI_RELEASE=1.
#   Port-only change (hooks, plist, Makefile): bump PORTREVISION.
UPSTREAM_VERSION=	24.4.1
UKI_RELEASE=	1
DISTVERSION=	${UPSTREAM_VERSION}.${UKI_RELEASE}
PORTREVISION=	0
CATEGORIES=	net python
PKGNAMEPREFIX=	${PYTHON_PKGNAMEPREFIX}

# TODO: point at the real UKI team address before this ever actually builds
MAINTAINER=	alex.luehm@ultimateknowledge.com
COMMENT=	UKI cloud-init fork (pfSense support) for use on pfSense images
WWW=		https://github.com/uki-code/cloud-init

LICENSE=	APACHE20 GPLv3
LICENSE_COMB=	dual
LICENSE_FILE_APACHE20=	${WRKSRC}/LICENSE-Apache2.0
LICENSE_FILE_GPLv3=	${WRKSRC}/LICENSE-GPLv3

# Base list carried over from the real net/cloud-init port (minus netifaces,
# which upstream cloud-init no longer uses), plus lxml for editing pfSense's
# config.xml (cloudinit/distros/pfsense_config.py). Passwords are hashed by
# pfSense's own PHP, so no bcrypt. sudo backs the "sudo:" user-data key.
RUN_DEPENDS=	${PYTHON_PKGNAMEPREFIX}configobj>0:devel/py-configobj@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}Jinja2>0:devel/py-Jinja2@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}jsonpatch>0:devel/py-jsonpatch@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}jsonpointer>0:devel/py-jsonpointer@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}jsonschema>0:devel/py-jsonschema@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}oauthlib>0:security/py-oauthlib@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}pyserial>0:comms/py-pyserial@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}requests>0:www/py-requests@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}yaml>0:devel/py-yaml@${PY_FLAVOR} \
		${PYTHON_PKGNAMEPREFIX}lxml>0:devel/py-lxml@${PY_FLAVOR} \
		sudo>0:security/sudo

USES=		python shebangfix
USE_GITHUB=	yes
GH_ACCOUNT=	uki-code
GH_PROJECT=	cloud-init
# The fork tag to fetch, derived from the version above. Override only for a
# local test build of a candidate tag (never published):
#   make GH_TAGNAME=24.4.1+uki2-wip.1 ...
GH_TAGNAME?=	${UPSTREAM_VERSION}+uki${UKI_RELEASE}
USE_PYTHON=	autoplist distutils
# cloud-init's own Python package version is the upstream one (setup.py).
PYDISTUTILS_PKGVERSION=	${UPSTREAM_VERSION}
# --distro=pfsense pins cloud.cfg.tmpl's rendering to the pfsense variant
# (distro/default_user/network.renderers/disable_root) at install time --
# without it, the poudriere build jail (plain FreeBSD, not real pfSense)
# would auto-detect "freebsd" instead. Requires uki-code/cloud-init to carry
# "pfsense" in tools/render-template's VARIANTS and in cloud.cfg.tmpl's
# disable_root allowlist (both added upstream in the fork for 24.4.1+uki1).
PYDISTUTILS_INSTALLARGS+=	"--init-system=sysvinit_freebsd" "--distro=pfsense"

SHEBANG_FILES=	tools/hook-hotplug tools/read-dependencies tools/read-version \
		tools/validate-yaml.py

# pfSense-rc never consults rc.conf (cloudinit_enable) for these rc.d
# scripts, so the package wires each cloud-init stage into pfSense's own boot
# hooks (see pkg-message):
#   init-local    /etc/rc.custom_boot_early (pkg-install), before rc.bootup
#                 reads config.xml
#   init          a system/shellcmd entry (files/usr/local/pkg/cloud-init-uki.inc)
#   config, final rc.d/cloudinit.sh, run late by rc.start_packages
# pkg-install/pkg-deinstall follow net-mgmt/pfSense-pkg-bandwidthd.
SUB_FILES=	pkg-install pkg-deinstall cloudinit.sh pkg-message
SUB_LIST=	PORTNAME=${PORTNAME}

# Conflicts
CONFLICTS_INSTALL=	cloud-init-devel cloud-init

# Standard bsd.port.mk variables
ETCDIR=		${PREFIX}/etc/cloud
# setup.py hardcodes "share/doc/cloud-init" for all its doc data_files
# (module-docs, examples, ...) regardless of package name, so DOCSDIR must be
# pinned here too -- otherwise it defaults to ${PORTNAME} (cloud-init-uki),
# the post-install @dir substitution for module-docs never matches the real
# plist path, and pkg-static fails trying to checksum that directory as if
# it were a plain file.
DOCSDIR=	${PREFIX}/share/doc/cloud-init

NO_ARCH=	yes

MAN1FILES=	cloud-id.1 cloud-init-per.1 cloud-init.1

PLIST_FILES+=	${MAN1FILES:S|^|share/man/man1/|:S|.1$|.1.gz|}

# pfSense package registration (shellcmd install/deinstall hook) and the
# late-stage script; see the SUB_FILES comment above. No GUI page:
# deliberately no <menu>/<tabs> in pkg/cloud-init-uki.xml.
PLIST_FILES+=	share/pfSense-pkg-cloud-init-uki/info.xml \
		pkg/cloud-init-uki.xml \
		pkg/cloud-init-uki.inc \
		etc/rc.d/cloudinit.sh
PLIST_DIRS+=	share/pfSense-pkg-cloud-init-uki

.include <bsd.port.options.mk>

# home_dir (/home vs /usr/home) is deliberately NOT patched here the way the
# real port patches cloudinit/distros/freebsd.py directly -- pfsense.Distro
# (cloudinit/distros/pfsense.py) already carries its own home_dir override,
# which takes effect however cloud-init is installed. See the plan.

.if ${OPSYS} == FreeBSD && ${OSVERSION} >= 1500000
EXTRA_PATCHES+=	${PATCHDIR}/extra-cloudinit_netinfo.py
.endif

.include <bsd.port.pre.mk>


post-patch:
	${REINPLACE_CMD} -e 's|%%PREFIX%%|${STAGEDIR}${PREFIX}|g' ${WRKSRC}/setup.py
	${REINPLACE_CMD} -e 's|%%PREFIX%%|${PREFIX}|g' ${WRKSRC}/cloudinit/settings.py
	${REINPLACE_CMD} -e 's|@@PACKAGED_VERSION@@|${GH_TAGNAME}|g' ${WRKSRC}/cloudinit/version.py
	${RM} ${WRKSRC}/config/cloud.cfg.d/99_freebsd.cfg.orig

post-install:
	${MV} ${STAGEDIR}${ETCDIR}/cloud.cfg ${STAGEDIR}${ETCDIR}/cloud.cfg.sample
	${MV} ${STAGEDIR}${ETCDIR}/cloud.cfg.d/05_logging.cfg ${STAGEDIR}${ETCDIR}/cloud.cfg.d/05_logging.cfg.sample
	${MV} ${STAGEDIR}${ETCDIR}/cloud.cfg.d/99_freebsd.cfg ${STAGEDIR}${ETCDIR}/cloud.cfg.d/99_freebsd.cfg.sample
	${REINPLACE_CMD} -e 's|^.*\.cfg$$|@sample &.sample|'  \
		-e 's|${ETCDIR}/clean.d|@dir ${ETCDIR}/clean.d|' \
		-e 's|${DOCSDIR}/module-docs|@dir ${DOCSDIR}/module-docs|' \
		${_PYTHONPKGLIST}
.for man in ${MAN1FILES}
		${INSTALL_MAN} ${WRKSRC}/doc/man/${man} ${STAGEDIR}${PREFIX}/share/man/man1
.endfor
	${MKDIR} ${STAGEDIR}${PREFIX}/share/pfSense-pkg-cloud-init-uki
	${INSTALL_DATA} ${FILESDIR}${PREFIX}/share/pfSense-pkg-cloud-init-uki/info.xml \
		${STAGEDIR}${PREFIX}/share/pfSense-pkg-cloud-init-uki
	${REINPLACE_CMD} -e 's|%%PKGVERSION%%|${PKGVERSION}|' \
		${STAGEDIR}${PREFIX}/share/pfSense-pkg-cloud-init-uki/info.xml
	${MKDIR} ${STAGEDIR}${PREFIX}/pkg
	${INSTALL_DATA} ${FILESDIR}${PREFIX}/pkg/cloud-init-uki.xml \
		${STAGEDIR}${PREFIX}/pkg
	${INSTALL_DATA} ${FILESDIR}${PREFIX}/pkg/cloud-init-uki.inc \
		${STAGEDIR}${PREFIX}/pkg
	${INSTALL_SCRIPT} ${WRKDIR}/cloudinit.sh ${STAGEDIR}${PREFIX}/etc/rc.d/cloudinit.sh

.include <bsd.port.post.mk>
