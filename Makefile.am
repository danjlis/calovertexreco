AUTOMAKE_OPTIONS = foreign

AM_CPPFLAGS = \
  -I$(includedir) \
  -isystem$(OFFLINE_MAIN)/include \
  -isystem$(ROOTSYS)/include


AM_LDFLAGS = \
  -L$(libdir) \
  -L$(OFFLINE_MAIN)/lib \
  -L$(OFFLINE_MAIN)/lib64 \
  -L$(ROOTSYS)/lib

lib_LTLIBRARIES = \
  libcalovertex.la

pkginclude_HEADERS = \
  CaloVertex.h

pcmdir = $(libdir)
nobase_dist_pcm_DATA = 

libcalovertex_la_SOURCES = \
  CaloVertex.cc

libcalovertex_la_LIBADD = \
  -lglobalvertex \
  -lSubsysReco \
  -lg4jets \
  -lg4dst \
  -ljetbase

%_Dict.cc: %.h %LinkDef.h
	rootcint -f $@ @CINTDEFS@ $(DEFAULT_INCLUDES) $(AM_CPPFLAGS) $^

#just to get the dependency
%_Dict_rdict.pcm: %_Dict.cc ;

BUILT_SOURCES = testexternals.cc

noinst_PROGRAMS = \
  testexternals_calovertex

testexternals_calovertex_SOURCES = testexternals.cc
testexternals_calovertex_LDADD   = libcalovertex.la

testexternals.cc:
	echo "//*** this is a generated file. Do not commit, do not edit" > $@
	echo "int main()" >> $@
	echo "{" >> $@
	echo "  return 0;" >> $@
	echo "}" >> $@

clean-local:
	rm -f $(BUILT_SOURCES)
