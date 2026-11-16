#ifndef WAREHOUSE_COMMON_TYPES_H
#define WAREHOUSE_COMMON_TYPES_H

#include <string>

namespace warehouse {

using Id = long long;

struct Date {
    int year = 2026;
    int month = 1;
    int day = 1;

    bool operator==(const Date& other) const {
        return year == other.year && month == other.month && day == other.day;
    }

    bool operator!=(const Date& other) const {
        return !(*this == other);
    }

    bool operator<(const Date& other) const {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        return day < other.day;
    }

    std::string toString() const {
        auto pad = [](int value) {
            std::string text = std::to_string(value);
            return text.size() < 2 ? "0" + text : text;
        };
        return std::to_string(year) + "-" + pad(month) + "-" + pad(day);
    }
};

enum class ZoneType { Ambient, Cold, Frozen, Hazardous, Bulk };
enum class DockType { Incoming, Outgoing, CrossDock };
enum class HazardClass { None, Flammable, Corrosive, Toxic, Explosive };
enum class PalletFormat { Euro, Industrial, Custom };
enum class ItemStatus { Available, Reserved, Quarantine, Depleted, Expired };
enum class MovementType { Receipt, Shipment, Transfer, Adjustment, Return };
enum class CountStatus { Planned, InProgress, Closed, Cancelled };
enum class OrderType { Sale, Transfer, Internal };
enum class OrderStatus { New, Confirmed, InProgress, Shipped, Cancelled, Closed };
enum class OrderLineStatus { Pending, Picking, Shipped, Cancelled, Done };
enum class PurchaseStatus { Draft, Sent, PartiallyReceived, Received, Cancelled };
enum class ReceiptStatus { Expected, Inspecting, Accepted, Rejected, Completed };
enum class ShipmentStatus { Draft, Ready, Loaded, Dispatched, Delivered, Cancelled };
enum class ReturnStatus { Requested, Approved, Inspected, Restocked, Rejected };
enum class ReturnCondition { New, LikeNew, Used, Damaged, Expired };
enum class TaskType { Pick, Putaway, Move, Replenishment };
enum class TaskStatus { Pending, Assigned, InProgress, Done, Cancelled, Failed };
enum class TaskPriority { Low, Normal, High, Urgent };
enum class PutawayStrategy { NearestEmpty, CapacityFit, ZoneFixed };
enum class WaveStatus { Open, Closed, Released };
enum class SerialStatus { InStock, Sold, Installed, Deactivated };
enum class EquipmentStatus { Idle, Working, Broken, Maintenance };
enum class TruckStatus { Empty, Loading, OnRoute, InService };
enum class CustomerLevel { Regular, Silver, Gold, Platinum };
enum class MaintenanceType { Preventive, Repair, Diagnostics };
enum class DefectSeverity { Minor, Major, Critical };
enum class InspectionStatus { Pending, Passed, Failed };
enum class ReportType { Stock, Tasks, Shipments, Audit, Financial };

}  // namespace warehouse

#endif  // WAREHOUSE_COMMON_TYPES_H
