<?php
/*
 * cloud-init-uki.inc
 *
 * Registers the system/shellcmd entry that runs cloud-init's init stage.
 * rc.bootup runs shellcmd entries (system_do_shell_commands()) after
 * interfaces, routes, DNS, sshd and the account sync are up, which is
 * where cloud-init's init stage expects to run. "onestart" bypasses the
 * rc.conf cloudinit_enable check: pfSense-rc never consults rc.conf for
 * package rc.d scripts.
 *
 * The local stage is wired from /etc/rc.custom_boot_early and the config
 * and final stages from rc.d/cloudinit.sh; see pkg-install.
 */

require_once("config.inc");

define('CLOUD_INIT_UKI_SHELLCMD',
    '[ -x /usr/local/etc/rc.d/cloudinit ] && /usr/local/etc/rc.d/cloudinit onestart');

/* system/shellcmd without our entry, always as a list. */
function cloud_init_uki_other_shellcmds() {
	$cmds = config_get_path('system/shellcmd', []);
	if (!is_array($cmds)) {
		$cmds = ($cmds === '') ? [] : [$cmds];
	}
	return array_values(array_filter($cmds, function ($cmd) {
		return $cmd !== CLOUD_INIT_UKI_SHELLCMD;
	}));
}

function cloud_init_uki_install() {
	$cmds = cloud_init_uki_other_shellcmds();
	$cmds[] = CLOUD_INIT_UKI_SHELLCMD;
	config_set_path('system/shellcmd', $cmds);
	write_config('cloud-init-uki: run cloud-init init from shellcmd');
}

function cloud_init_uki_deinstall() {
	$cmds = cloud_init_uki_other_shellcmds();
	if (empty($cmds)) {
		config_del_path('system/shellcmd');
	} else {
		config_set_path('system/shellcmd', $cmds);
	}
	write_config('cloud-init-uki: remove cloud-init shellcmd');
}
