#!/bin/sh

ruby gen_progmem.rb index-on.html > html_index_on.h
ruby gen_progmem.rb index-off.html > html_index_off.h
ruby gen_progmem.rb config.html > html_config.h
