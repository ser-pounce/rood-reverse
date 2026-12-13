SPLAT      ?= $(VPYTHON) -m splat
SPLATFLAGS ?= split --disassemble-all

PYTHONDEPS += splat64[mips]

.PRECIOUS: $(BUILD)/config/%/paths.yaml

$(BUILD)/config/%/paths.yaml: config/paths.template.yaml | $$(@D)/
	$(ECHO) Generating $@
	sed -e 's|@NAME@|$*|g' -e 's|@BUILD@|$(BUILD)|g' $< > $@

$(BUILD)/config/%/link.d: $$(wildcard $(addprefix config/%/,splat.yaml Makefile symbol_addrs.txt) assets/%/*.yaml) config/splat.config.yaml $(BUILD)/config/%/paths.yaml | $$(@D)/
	$(ECHO) Splitting $*
	$(SPLAT) $(SPLATFLAGS) config/splat.config.yaml $(BUILD)/config/$*/paths.yaml $< $(if $(DEBUG),,> $(BUILD)/config/$*/splat.log 2> /dev/null)
