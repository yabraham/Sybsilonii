ifneq ($(CPU),)
ifeq ($(shell ls -d $(BASEDIR)/architectures/$(ARCH)/processors/$(CPU) 2>/dev/null),)
$(error ERROR: $$CPU must refer to an existing processor subdirectory under architectures/$(ARCH)/processors))
endif
-include $(BASEDIR)/architectures/$(ARCH)/processors/$(CPU)/aliases.mk
-include $(BASEDIR)/architectures/$(ARCH)/processors/$(CPU)/features.mk
-include $(BASEDIR)/architectures/$(ARCH)/processors/$(CPU)/toolchains/$(TOOLCHAIN).mk
endif
