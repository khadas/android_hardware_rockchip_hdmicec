/*
 * Copyright (C) 2010 The Android Open Source Project
 * Copyright (C) 2012, The Linux Foundation. All rights reserved.
 *
 * Not a Contribution, Apache license notifications and license are
 * retained for attribution purposes only.

 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include <hardware/hdmi_cec.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <cutils/log.h>
#include <cutils/atomic.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <cutils/properties.h>
#include "hdmicec.h"

#define SIGNAL_HDMI_HPD_PHYSICAL	0
#define SIGNAL_HDMI_HPD_STATUS_BIT	1

void hdmi_connection_get_port_info(struct hdmi_connection_context_t* ctx, struct hdmi_port_info* list[], int* total)
{
	int val = 0;
	int support = 0;

	ALOGI("%s", __func__);
	if (ctx->fd > 0) {
        int ret = ioctl(ctx->fd, CEC_ADAP_G_PHYS_ADDR, &val);
		if (!ret) {
			ALOGE("%s get port phy addr %x\n", __func__, val);
			if (val && (val != 0xffff))
				support = 1;
		}
	} else {
		ALOGE("%s open HDMI_DEV_PATH error", __FUNCTION__);
	}
	list[0] = &ctx->port;
	list[0]->type = HDMI_OUTPUT;
	list[0]->port_id = HDMI_CEC_PORT_ID;
	list[0]->cec_supported = support;
	list[0]->arc_supported = 0;
	list[0]->physical_address = val;
	*total = 1;
}

void hdmi_connection_register_event_callback(struct hdmi_connection_context_t* ctx, event_callback_t callback, void* arg)
{
	ALOGI("%s", __func__);
	ctx->connection_event_callback = callback;
	ctx->connection_arg = arg;
}

int hdmi_connection_is_connected(struct hdmi_connection_context_t* ctx, int port_id)
{
	(void)port_id;

	ALOGI("%s", __func__);
	if (ctx->hotplug)
		return HDMI_CONNECTED;
	else
		return HDMI_NOT_CONNECTED;
}

int hdmi_connection_set_phd_signal(struct hdmi_connection_context_t* ctx, int port_id, int signal)
{
	//struct hdmi_cec_context_t* ctx = (struct hdmi_cec_context_t*)dev;
	(void)ctx;(void)port_id;(void)signal;

	ALOGI("%s %d", __func__, port_id);
	return 0;
}

int hdmi_connection_get_phd_signal(struct hdmi_connection_context_t* ctx, int port_id)
{
	//struct hdmi_cec_context_t* ctx = (struct hdmi_cec_context_t*)dev;
	(void)ctx;(void)port_id;(void)signal;

	ALOGI("%s %d", __func__, port_id);
	return SIGNAL_HDMI_HPD_PHYSICAL;
}



int rk_hdmi_connection_destroy(struct hdmi_connection_context_t *ctx)
{
	ALOGI("rk_hdmi_connection_destroy.");

	if (ctx) {
		ctx->phy_addr = 0;
		close(ctx->fd);
		//free(ctx);
	}

	return 0;
}


int rk_hdmi_connection_init(struct hdmi_connection_context_t *dev)
{
	ALOGI("rk_hdmi_connection_init.");
	if(NULL == dev){
		ALOGE("%s rk_hdmi_connection_init error!", __func__);
		return 0;
	}
	/* initialize our state here */
	memset(dev, 0, sizeof(struct hdmi_connection_context_t));

	dev->cec_init = false;
	dev->phy_addr = 0;
	dev->fd = open(HDMI_DEV_CONNECTION_PATH,O_RDWR | O_CLOEXEC,0);
	ALOGE(HDMI_DEV_CONNECTION_PATH);
	ALOGE("\n");
	if (dev->fd < 0) {
		ALOGE("%s open error!", __func__);
		ALOGE("hdmi connection %s\n", strerror(errno));
	}
	ALOGI("%s dev->fd = %d", __func__, dev->fd);
	//property_set("vendor.sys.hdmicec.version",HDMI_CEC_HAL_VERSION);

	init_connection_uevent_thread(dev);

	ALOGI("rockchip hdmi connection modules loaded AIDL implementation library.");
	return 0;
}



