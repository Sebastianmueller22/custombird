#line 9 "/home/kern/bird/bird/client/cmds.Y"
{ "quit", "", "Quit the client", 1 },
#line 10 "/home/kern/bird/bird/client/cmds.Y"
{ "exit", "", "Exit the client", 1 },
#line 11 "/home/kern/bird/bird/client/cmds.Y"
{ "help", "", "Description of the help system", 1 },
#line 609 "/home/kern/bird/bird/nest/config.Y"
{ "show", "...", "Show status information", 0 },
#line 611 "/home/kern/bird/bird/nest/config.Y"
{ "show status", "", "Show router status", 1 },
#line 614 "/home/kern/bird/bird/nest/config.Y"
{ "show memory", "", "Show memory usage", 1 },
#line 617 "/home/kern/bird/bird/nest/config.Y"
{ "show protocols", "[<protocol> | \"<pattern>\"]", "Show routing protocols", 1 },
#line 620 "/home/kern/bird/bird/nest/config.Y"
{ "show protocols all", "[<protocol> | \"<pattern>\"]", "Show routing protocol details", 1 },
#line 628 "/home/kern/bird/bird/nest/config.Y"
{ "show interfaces", "", "Show network interfaces", 1 },
#line 631 "/home/kern/bird/bird/nest/config.Y"
{ "show interfaces summary", "", "Show summary of network interfaces", 1 },
#line 634 "/home/kern/bird/bird/nest/config.Y"
{ "show route", "...", "Show routing table", 0 },
#line 635 "/home/kern/bird/bird/nest/config.Y"
{ "show route", "[<prefix>|for <prefix>|for <ip>|in <prefix>] [table <t>] [(import|export) table <p>.<c>] [filter <f>|where <cond>] [all] [primary] [filtered] [(export|preexport|noexport) <p>] [protocol <p>] [stats|count]", "Show routing table", 1 },
#line 638 "/home/kern/bird/bird/nest/config.Y"
{ "show route for", "<ip>|<prefix>", "", 1, .is_option = 1 },
#line 639 "/home/kern/bird/bird/nest/config.Y"
{ "show route in", "<prefix>", "", 1, .is_option = 1 },
#line 640 "/home/kern/bird/bird/nest/config.Y"
{ "show route table", "<t>", "", 1, .is_option = 1 },
#line 641 "/home/kern/bird/bird/nest/config.Y"
{ "show route filter", "<f>", "", 1, .is_option = 1 },
#line 642 "/home/kern/bird/bird/nest/config.Y"
{ "show route where", "<cond>", "", 1, .is_option = 1 },
#line 643 "/home/kern/bird/bird/nest/config.Y"
{ "show route all", "", "", 1, .is_option = 1 },
#line 644 "/home/kern/bird/bird/nest/config.Y"
{ "show route primary", "", "", 1, .is_option = 1 },
#line 645 "/home/kern/bird/bird/nest/config.Y"
{ "show route filtered", "", "", 1, .is_option = 1 },
#line 646 "/home/kern/bird/bird/nest/config.Y"
{ "show route import", "<p>[.<c>]", "", 1, .is_option = 1 },
#line 647 "/home/kern/bird/bird/nest/config.Y"
{ "show route export", "<p>[.<c>]", "", 1, .is_option = 1 },
#line 648 "/home/kern/bird/bird/nest/config.Y"
{ "show route exported", "<p>[.<c>]", "", 1, .is_option = 1 },
#line 649 "/home/kern/bird/bird/nest/config.Y"
{ "show route preexport", "<p>[.<c>]", "", 1, .is_option = 1 },
#line 650 "/home/kern/bird/bird/nest/config.Y"
{ "show route noexport", "<p>[.<c>]", "", 1, .is_option = 1 },
#line 651 "/home/kern/bird/bird/nest/config.Y"
{ "show route protocol", "<p>", "", 1, .is_option = 1 },
#line 652 "/home/kern/bird/bird/nest/config.Y"
{ "show route stats", "", "", 1, .is_option = 1 },
#line 653 "/home/kern/bird/bird/nest/config.Y"
{ "show route count", "", "", 1, .is_option = 1 },
#line 857 "/home/kern/bird/bird/nest/config.Y"
{ "show symbols", "...", "Show all known symbolic names", 0 },
#line 858 "/home/kern/bird/bird/nest/config.Y"
{ "show symbols", "[table|filter|function|protocol|template|<symbol>]", "Show all known symbolic names", 1 },
#line 861 "/home/kern/bird/bird/nest/config.Y"
{ "show symbols table", "", "", 1, .is_option = 1 },
#line 862 "/home/kern/bird/bird/nest/config.Y"
{ "show symbols filter", "", "", 1, .is_option = 1 },
#line 863 "/home/kern/bird/bird/nest/config.Y"
{ "show symbols function", "", "", 1, .is_option = 1 },
#line 864 "/home/kern/bird/bird/nest/config.Y"
{ "show symbols protocol", "", "", 1, .is_option = 1 },
#line 865 "/home/kern/bird/bird/nest/config.Y"
{ "show symbols template", "", "", 1, .is_option = 1 },
#line 879 "/home/kern/bird/bird/nest/config.Y"
{ "dump", "...", "Dump debugging information to the given file", 0 },
#line 880 "/home/kern/bird/bird/nest/config.Y"
{ "dump resources", "", "Dump all allocated resource", 1 },
#line 882 "/home/kern/bird/bird/nest/config.Y"
{ "dump sockets", "", "Dump open sockets", 1 },
#line 884 "/home/kern/bird/bird/nest/config.Y"
{ "dump ao keys", "", "Dump TCP-AO keys on sockets ", 1 },
#line 886 "/home/kern/bird/bird/nest/config.Y"
{ "dump events", "", "Dump event log", 1 },
#line 888 "/home/kern/bird/bird/nest/config.Y"
{ "dump interfaces", "", "Dump interface information", 1 },
#line 890 "/home/kern/bird/bird/nest/config.Y"
{ "dump neighbors", "", "Dump neighbor cache", 1 },
#line 892 "/home/kern/bird/bird/nest/config.Y"
{ "dump attributes", "", "Dump attribute cache", 1 },
#line 894 "/home/kern/bird/bird/nest/config.Y"
{ "dump routes", "", "Dump routing table", 1 },
#line 896 "/home/kern/bird/bird/nest/config.Y"
{ "dump protocols", "", "Dump protocol information", 1 },
#line 898 "/home/kern/bird/bird/nest/config.Y"
{ "dump filter all", "", "Dump all filters in linearized form", 1 },
#line 901 "/home/kern/bird/bird/nest/config.Y"
{ "eval", "<expr>", "Evaluate an expression", 1 },
#line 904 "/home/kern/bird/bird/nest/config.Y"
{ "echo", "...", "Control echoing of log messages", 0 },
#line 905 "/home/kern/bird/bird/nest/config.Y"
{ "echo", "(all | off | { debug|trace|info|remote|warning|error|auth [, ...] }) [<buffer-size>]", "Control echoing of log messages", 1 },
#line 924 "/home/kern/bird/bird/nest/config.Y"
{ "disable", "(<protocol> | \"<pattern>\" | all) [message]", "Disable protocol", 1 },
#line 926 "/home/kern/bird/bird/nest/config.Y"
{ "enable", "(<protocol> | \"<pattern>\" | all) [message]", "Enable protocol", 1 },
#line 928 "/home/kern/bird/bird/nest/config.Y"
{ "restart", "(<protocol> | \"<pattern>\" | all) [message]", "Restart protocol", 1 },
#line 930 "/home/kern/bird/bird/nest/config.Y"
{ "reload", "<protocol> | \"<pattern>\" | all", "Reload protocol", 1 },
#line 932 "/home/kern/bird/bird/nest/config.Y"
{ "reload in", "<protocol> | \"<pattern>\" | all", "Reload protocol (just imported routes)", 1 },
#line 934 "/home/kern/bird/bird/nest/config.Y"
{ "reload out", "<protocol> | \"<pattern>\" | all", "Reload protocol (just exported routes)", 1 },
#line 937 "/home/kern/bird/bird/nest/config.Y"
{ "debug", "...", "Control protocol debugging via BIRD logs", 0 },
#line 938 "/home/kern/bird/bird/nest/config.Y"
{ "debug", "(<protocol> | <channel> | \"<pattern>\" | all) (all | off | { states|routes|filters|interfaces|events|packets [, ...] })", "Control protocol debugging via BIRD logs", 1 },
#line 941 "/home/kern/bird/bird/nest/config.Y"
{ "debug all", "", "", 1, .is_option = 1 },
#line 942 "/home/kern/bird/bird/nest/config.Y"
{ "debug off", "", "", 1, .is_option = 1 },
#line 943 "/home/kern/bird/bird/nest/config.Y"
{ "debug states", "", "", 1, .is_option = 1 },
#line 944 "/home/kern/bird/bird/nest/config.Y"
{ "debug routes", "", "", 1, .is_option = 1 },
#line 945 "/home/kern/bird/bird/nest/config.Y"
{ "debug filters", "", "", 1, .is_option = 1 },
#line 946 "/home/kern/bird/bird/nest/config.Y"
{ "debug interfaces", "", "", 1, .is_option = 1 },
#line 947 "/home/kern/bird/bird/nest/config.Y"
{ "debug events", "", "", 1, .is_option = 1 },
#line 948 "/home/kern/bird/bird/nest/config.Y"
{ "debug packets", "", "", 1, .is_option = 1 },
#line 955 "/home/kern/bird/bird/nest/config.Y"
{ "mrtdump", "...", "Control protocol debugging via MRTdump files", 0 },
#line 956 "/home/kern/bird/bird/nest/config.Y"
{ "mrtdump", "(<protocol> | \"<pattern>\" | all) (all | off | { states|messages [, ...] })", "Control protocol debugging via MRTdump format", 1 },
#line 959 "/home/kern/bird/bird/nest/config.Y"
{ "restrict", "", "Restrict current CLI session to safe commands", 1 },
#line 962 "/home/kern/bird/bird/nest/config.Y"
{ "timeformat", "...", "Set time format for this CLI session", 0 },
#line 963 "/home/kern/bird/bird/nest/config.Y"
{ "timeformat", "\"<format1>\" [limit \"format2\"] | iso (short | long) [ ms | us ]", "Set time format for this CLI session", 1 },
#line 966 "/home/kern/bird/bird/nest/config.Y"
{ "timeformat iso", "", "", 1, .is_option = 1 },
#line 967 "/home/kern/bird/bird/nest/config.Y"
{ "timeformat short", "", "", 1, .is_option = 1 },
#line 968 "/home/kern/bird/bird/nest/config.Y"
{ "timeformat long", "", "", 1, .is_option = 1 },
#line 969 "/home/kern/bird/bird/nest/config.Y"
{ "timeformat ms", "", "", 1, .is_option = 1 },
#line 970 "/home/kern/bird/bird/nest/config.Y"
{ "timeformat us", "", "", 1, .is_option = 1 },
#line 194 "/home/kern/bird/bird/nest/mpls.Y"
{ "show mpls ranges", "[<MPLS domain> | <MPLS range>]", "Show MPLS ranges", 1 },
#line 233 "/home/kern/bird/bird/proto/bfd/config.Y"
{ "show bfd", "...", "Show information about BFD protocol", 0 },
#line 235 "/home/kern/bird/bird/proto/bfd/config.Y"
{ "show bfd sessions", "...", "Show information about BFD sessions", 0 },
#line 236 "/home/kern/bird/bird/proto/bfd/config.Y"
{ "show bfd sessions", "[<name>] [address <ip|prefix>] [(interface|dev) \"<name>\"] [ipv4|ipv6] [direct|multihop] [all]", "Show information about BFD sessions", 1 },
#line 239 "/home/kern/bird/bird/proto/bfd/config.Y"
{ "show bfd sessions address", "<ip>|<prefix>", "", 1, .is_option = 1 },
#line 240 "/home/kern/bird/bird/proto/bfd/config.Y"
{ "show bfd sessions interface", "\"<name>\"", "", 1, .is_option = 1 },
#line 241 "/home/kern/bird/bird/proto/bfd/config.Y"
{ "show bfd sessions dev", "\"<name>\"", "", 1, .is_option = 1 },
#line 242 "/home/kern/bird/bird/proto/bfd/config.Y"
{ "show bfd sessions all", "", "", 1, .is_option = 1 },
#line 243 "/home/kern/bird/bird/proto/bfd/config.Y"
{ "show bfd sessions ipv4", "", "", 1, .is_option = 1 },
#line 244 "/home/kern/bird/bird/proto/bfd/config.Y"
{ "show bfd sessions ipv6", "", "", 1, .is_option = 1 },
#line 245 "/home/kern/bird/bird/proto/bfd/config.Y"
{ "show bfd sessions direct", "", "", 1, .is_option = 1 },
#line 246 "/home/kern/bird/bird/proto/bfd/config.Y"
{ "show bfd sessions multihop", "", "", 1, .is_option = 1 },
#line 192 "/home/kern/bird/bird/proto/babel/config.Y"
{ "show babel", "...", "Show information about Babel protocol", 0 },
#line 194 "/home/kern/bird/bird/proto/babel/config.Y"
{ "show babel interfaces", "[<name>] [\"<interface>\"]", "Show information about Babel interfaces", 1 },
#line 197 "/home/kern/bird/bird/proto/babel/config.Y"
{ "show babel neighbors", "[<name>] [\"<interface>\"]", "Show information about Babel neighbors", 1 },
#line 200 "/home/kern/bird/bird/proto/babel/config.Y"
{ "show babel entries", "[<name>]", "Show information about Babel prefix entries", 1 },
#line 203 "/home/kern/bird/bird/proto/babel/config.Y"
{ "show babel routes", "[<name>]", "Show information about Babel route entries", 1 },
#line 52 "/home/kern/bird/bird/proto/mrt/config.Y"
{ "mrt dump", "[table <name>|\"<pattern>\"] [to \"<file>\"] [filter <filter>|where <where filter>] ", "Save MRT Table Dump into a file", 0 },
#line 53 "/home/kern/bird/bird/proto/mrt/config.Y"
{ "mrt dump", "[table <name>|\"<pattern>\"] [to \"<file>\"] [filter <filter>|where <where filter>]", "Save mrt table dump v2 of table name <t> right now", 1 },
#line 56 "/home/kern/bird/bird/proto/mrt/config.Y"
{ "mrt dump table", "<name>|\"<pattern>\"", "", 1, .is_option = 1 },
#line 57 "/home/kern/bird/bird/proto/mrt/config.Y"
{ "mrt dump to", "\"<file>\"", "", 1, .is_option = 1 },
#line 58 "/home/kern/bird/bird/proto/mrt/config.Y"
{ "mrt dump filter", "<filter>", "", 1, .is_option = 1 },
#line 59 "/home/kern/bird/bird/proto/mrt/config.Y"
{ "mrt dump where", "<where filter>", "", 1, .is_option = 1 },
#line 514 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf", "...", "Show information about OSPF protocol", 0 },
#line 515 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf", "[<name>]", "Show information about OSPF protocol", 1 },
#line 518 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf neighbors", "[<name>] [\"<interface>\"]", "Show information about OSPF neighbors", 1 },
#line 521 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf interface", "[<name>] [\"<interface>\"]", "Show information about interface", 1 },
#line 524 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf topology", "[all] [<name>]", "Show information about OSPF network topology", 0 },
#line 526 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf topology", "[<name>]", "Show information about reachable OSPF network topology", 1 },
#line 529 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf topology all", "[<name>]", "Show information about all OSPF network topology", 1 },
#line 532 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf state", "[all] [<name>]", "Show information about OSPF network state", 0 },
#line 534 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf state", "[<name>]", "Show information about reachable OSPF network state", 1 },
#line 537 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf state all", "[<name>]", "Show information about all OSPF network state", 1 },
#line 540 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf lsadb", "...", "Show content of OSPF LSA database", 0 },
#line 541 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf lsadb", "[global | area <id> | link] [type <num>] [lsid <id>] [self | router <id>] [<proto>]", "Show content of OSPF LSA database", 1 },
#line 549 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf lsadb global", "", "", 1, .is_option = 1 },
#line 550 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf lsadb area", "<id>", "", 1, .is_option = 1 },
#line 551 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf lsadb link", "", "", 1, .is_option = 1 },
#line 552 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf lsadb type", "<num>", "", 1, .is_option = 1 },
#line 553 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf lsadb lsid", "<id>", "", 1, .is_option = 1 },
#line 554 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf lsadb self", "", "", 1, .is_option = 1 },
#line 555 "/home/kern/bird/bird/proto/ospf/config.Y"
{ "show ospf lsadb router", "<id>", "", 1, .is_option = 1 },
#line 197 "/home/kern/bird/bird/proto/rip/config.Y"
{ "show rip", "...", "Show information about RIP protocol", 0 },
#line 199 "/home/kern/bird/bird/proto/rip/config.Y"
{ "show rip interfaces", "[<name>] [\"<interface>\"]", "Show information about RIP interfaces", 1 },
#line 202 "/home/kern/bird/bird/proto/rip/config.Y"
{ "show rip neighbors", "[<name>] [\"<interface>\"]", "Show information about RIP neighbors", 1 },
#line 205 "/home/kern/bird/bird/proto/static/config.Y"
{ "show static", "[<name>]", "Show details of static protocol", 1 },
#line 161 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ "configure", "...", "Reload configuration", 0 },
#line 163 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ "configure", "[\"<file>\"] [timeout [<sec>]]", "Reload configuration", 1 },
#line 166 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ "configure soft", "[\"<file>\"] [timeout [<sec>]]", "Reload configuration and ignore changes in filters", 1 },
#line 170 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ "configure timeout", "[<sec>]", "Reload configuration with undo timeout", 1 },
#line 171 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ "configure soft timeout", "[<sec>]", "Reload configuration with undo timeout", 1 },
#line 173 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ "configure confirm", "", "Confirm last configuration change - deactivate undo timeout", 1 },
#line 176 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ "configure undo", "", "Undo last configuration change", 1 },
#line 179 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ "configure status", "", "Show configuration status", 1 },
#line 182 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ "configure check", "[\"<file>\"]", "Parse configuration and check its validity", 1 },
#line 185 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ "down", "", "Shut the daemon down", 1 },
#line 188 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ "graceful", "restart", "Shut the daemon down for graceful restart", 0 },
#line 190 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ "graceful restart", "", "Shut the daemon down for graceful restart", 1 },
