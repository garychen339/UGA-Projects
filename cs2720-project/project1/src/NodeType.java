public class NodeType {
    public ItemType info;
    public NodeType next;

    public NodeType(ItemType type) {
        this.info = type;
        this.next = null;
    }
}
