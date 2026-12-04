# SETU-LINK Campus Topology Specification

## Sites & Port Allocations
- **BLD-A:** 420 ports (staff, student, voice, management, wireless-guest)
- **BLD-B:** 780 ports (staff, student, voice, management, wireless-guest)
- **BLD-C:** 640 ports (staff, student, voice, management, wireless-guest, **instrumentation**)
- **DC (Data Center):** 96 ports (servers, storage, management)

## Addressing & Growth Plan
- **IPv4 Supernet:** `10.20.0.0/16` (sized for +60% host growth over 5 years without re-addressing)
- **IPv6 Prefix:** `2001:db8:5e70::/48`
- **Routing & Failover:** FRRouting OSPF with dual uplinks (Week 8) and `< 5 s` convergence budget.
- **Services:** ISC Kea DHCP + relay, BIND9/Unbound authoritative & recursive DNS, Chrony NTP, and `linuxptp` on BLD-C instrumentation.
